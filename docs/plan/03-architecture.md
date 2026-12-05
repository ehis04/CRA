# 03 — Architecture

## 1. System overview

```
 ┌──────────────── Device (Pico 2 W, RP2350) ────────────────┐
 │ IMU (I2C) ─► sampler ─► features (RMS, peak, FFT bands)   │
 │ BME280 (I2C) ─► ambient                                   │
 │ features ─► anomaly model (C arrays, no heap)             │
 │ events + heartbeat + fw version/build id                  │
 │   └─► MQTT over TLS (lwIP MQTT app + Mbed TLS) ───────────┼──┐
 │ update: signed image verified before swap (M9)            │  │
 └───────────────────────────────────────────────────────────┘  │
                                                                 ▼
 ┌──────────────────────── Platform (Python 3.12) ─────────────────────────┐
 │ broker: Mosquitto (docker compose, local)                               │
 │ telemetry ingest ─► SQLite (readings, events, devices, fw versions)     │
 │ notes: event window ─► facts JSON ─► note writer (template | LLM) ─►    │
 │        number checker ─► stored shift note                              │
 │                                                                         │
 │ ── Assure (CRA pipeline) ──                                             │
 │ sbom: CMake File API + git + fingerprints ─► CycloneDX 1.6 / SPDX 2.3   │
 │ feeds: OSV, NVD 2.0, EUVD, CISA KEV ─► normalised advisories (cached)   │
 │ match: purl / CPE / name+version ranges ─► candidates                   │
 │ triage: compile set + config headers + map file ─► VEX (OpenVEX + CDX)  │
 │ cra: awareness event ─► clocks (24h / 72h / 14d | 1 month) ─► drafts    │
 │      ─► human approval ─► audit log (hash-chained, append-only)         │
 │ replay: frozen clock + historical feed snapshots                        │
 │                                                                         │
 │ dashboard: FastAPI + Jinja2 + htmx                                      │
 │   /machines  /events  /notes   /assure/sbom  /assure/vulns              │
 │   /assure/clocks  /assure/reports  /assure/audit                        │
 └─────────────────────────────────────────────────────────────────────────┘
 ┌──────────── CI (GitHub Actions) ────────────┐
 │ firmware build (arm-none-eabi, pico-sdk)    │
 │ host tests (ctest + Unity)                  │
 │ platform tests (pytest, ruff, mypy)         │
 │ sbom + vex generated and diffed vs expected │
 │ release on tag: uf2, sbom, vex, manifest    │
 └─────────────────────────────────────────────┘
```

A **device simulator** (`platform/sim/`) publishes the same MQTT messages as the real device, from recorded or synthetic data, so every platform milestone can be built and tested without hardware.

## 2. Repository layout

```
shiftnote/
├── AGENTS.md  CLAUDE.md  STATUS.md  README.md  LICENSE  Makefile
├── .agents/ .claude/ .githooks/ .github/          (from the kit)
├── docs/
│   ├── decisions.md  human-steps.md  design-system.md
│   ├── plan/                       (this pack)
│   ├── evaluation/                 (results, gold sets, method notes)
│   └── security/                   (threat model, disclosure policy, update policy)
├── firmware/
│   ├── AGENTS.md
│   ├── CMakeLists.txt  pico_sdk_import.cmake
│   ├── config/                     (mbedtls_config.h, lwipopts.h, tusb_config.h,
│   │                                btstack_config.h, secrets.example.h)
│   ├── src/                        (main.c, sensors/, features/, model/, net/, update/)
│   ├── include/
│   ├── tests/                      (host-built Unity tests for pure logic)
│   ├── sbom/expected/              (committed expected SBOM/VEX for diffing)
│   └── extern/pico-sdk             (git submodule, pinned tag)
├── platform/
│   ├── AGENTS.md
│   ├── pyproject.toml  uv.lock
│   ├── src/shiftnote/
│   │   ├── sbom/      (cmake_api.py, components.py, fingerprint.py, cyclonedx.py, spdx.py)
│   │   ├── feeds/     (osv.py, nvd.py, euvd.py, kev.py, cache.py, normalise.py)
│   │   ├── match/     (purl.py, cpe.py, ranges.py)
│   │   ├── triage/    (rules/, evidence.py, vex.py)
│   │   ├── cra/       (clocks.py, drafts.py, approval.py, audit.py, schema/)
│   │   ├── replay/    (clock.py, snapshots.py, scenario.py)
│   │   ├── telemetry/ (ingest.py, store.py)
│   │   ├── notes/     (facts.py, template_writer.py, llm_writer.py, checker.py)
│   │   ├── web/       (app.py, routes/, templates/, static/)
│   │   └── cli.py     (`shiftnote sbom|feeds|triage|cra|replay|notes|serve`)
│   ├── sim/           (device simulator)
│   └── tests/         (unit/, integration/, fixtures/)
├── model/             (training notebook-free scripts: features, train, export_c.py)
├── data/              (fixtures/, snapshots/ for replay; raw/ is gitignored)
├── tools/             (baseline runners: syft, trivy, scancode wrappers)
└── docker-compose.yml (mosquitto, platform)
```

Rename the repo only if HUMAN-03 picks a different name.

## 3. Tech stack (pin exact versions in M0 and record them in AGENTS.md)

| Area | Choice | Notes |
|---|---|---|
| MCU | Raspberry Pi Pico 2 W (RP2350, CYW43439) | Owner's kit: 2 boards, Debug Probe, BME280 |
| Firmware | C11, Pico SDK 2.x (latest stable at M0; 2.3.0 was released July 2026), CMake ≥ 3.20, arm-none-eabi-gcc | pico-sdk as a submodule pinned to a tag |
| Firmware tests | Unity (ThrowTheSwitch) host build via CTest | Pure logic only: features, model, parsers, version checks |
| Networking | lwIP MQTT client (`pico_lwip_mqtt`) + Mbed TLS via `pico_lwip_mbedtls` / `pico_mbedtls` | TLS to the local broker with a self-signed CA generated per install |
| Anomaly model | Own feature extraction + a small model trained in Python (start: per-band z-score / Mahalanobis on features; stretch: tiny dense autoencoder) exported as C arrays | No Edge Impulse (avoids an account and a closed toolchain). If TensorFlow Lite Micro is used later, it becomes an SBOM component, which is useful. |
| Platform | Python 3.12, uv, FastAPI, Jinja2, htmx, SQLite (SQLAlchemy 2 + Alembic), paho-mqtt, httpx, pydantic 2 | Postgres only if a measured need appears |
| SBOM | `cyclonedx-python-lib` (CycloneDX 1.6 JSON), SPDX 2.3 JSON written directly or via `spdx-tools`; validate both in CI | |
| VEX | OpenVEX JSON + CycloneDX VEX | |
| Vulnerability data | OSV API, NVD API 2.0, EUVD API (`https://euvdservices.enisa.europa.eu/api/`), CISA KEV JSON | Cache every response; tests use fixtures only |
| Baselines | Syft, Trivy, ScanCode Toolkit, Dependency-Track (for SBOM management comparison) | Run in CI job or Docker |
| Notes writer | Deterministic template writer (default) + optional language-model writer behind an interface | Model key optional (HUMAN-09); template path must always work |
| Quality | ruff, mypy (strict on `src/`), pytest, clang-format, cppcheck | |
| CI | GitHub Actions | Firmware build uses the official toolchain action or apt `gcc-arm-none-eabi` |

## 4. Key designs

### 4.1 Build-time firmware SBOM (M2)

1. CMake configure writes a File API query (`.cmake/api/v1/query/codemodel-v2`). After the build, read the reply to list every **source file compiled** into the `shiftnote` target and its include directories and compile definitions.
2. **Component mapping**, most reliable first:
   - path inside a git submodule → submodule name, URL, commit, `git describe --tags`
   - path inside a known vendored folder of the Pico SDK (`lib/lwip`, `lib/mbedtls`, `lib/tinyusb`, `lib/btstack`, `lib/cyw43-driver`, …) → read version from the component's own version header or tag (`MBEDTLS_VERSION_STRING`, `LWIP_VERSION_*`, `TUSB_VERSION_*`, BTstack/cyw43 tags)
   - otherwise → fingerprint the folder (sorted SHA-256 of files) and match against a small table of known upstream release fingerprints; unknown folders are reported as "unidentified" rather than guessed
3. Each component gets: name, version, purl (`pkg:github/…@…` or `pkg:generic/…`), CPE where one exists (Mbed TLS, lwIP), licence (SPDX id; see `04`), hashes, and a **compiled-files list** as a property. Files present in the tree but not compiled are excluded and counted.
4. Toolchain and build metadata (compiler version, SDK version, board, build type) go in the metadata section. Output is deterministic: sorted, no timestamps except metadata, so CI can diff against `firmware/sbom/expected/`.
5. Validate with the CycloneDX and SPDX validators; compare against BSI TR-03183 field expectations and record gaps.

### 4.2 Feeds and matching (M3)

- Normalise OSV, NVD, EUVD and KEV records into one `Advisory` model: ids and aliases (CVE, GHSA, EUVD), affected product identifiers (purl, CPE, vendor/product), version ranges, CVSS, EPSS where present, exploited flag + source + date, references.
- Matching uses purl first, then CPE, then normalised vendor/product with version ranges. Every match keeps the reason it matched.
- All HTTP goes through one client with caching, retries, rate limiting (NVD: much higher limit with an API key, HUMAN-08) and a custom User-Agent naming the project generically (EUVD rejects default Python user agents).

### 4.3 Build-aware triage and VEX (M4)

For each candidate, collect evidence and choose a status:

| Evidence | VEX status / justification |
|---|---|
| Component not in compile set | `not_affected` / `component_not_present` |
| Vulnerable source file not compiled | `not_affected` / `vulnerable_code_not_present` |
| Vulnerable feature disabled by config macro (e.g. `MBEDTLS_SSL_DTLS_CONNECTION_ID` undefined) | `not_affected` / `vulnerable_code_not_present` (config evidence) |
| Vulnerable function absent from linker map | `not_affected` / `vulnerable_code_not_in_execute_path` |
| None of the above | `affected` (or `under_investigation` if evidence is incomplete) |

The mapping from an advisory to "which file / macro / function" lives in versioned **triage rules** (`platform/src/shiftnote/triage/rules/*.yaml`), each with a source link (fix commit, advisory text). Rules are written from upstream fix commits and advisories, never guessed; a candidate with no rule stays `under_investigation`. This is the part the evaluation measures.

### 4.4 CRA reporting workflow (M5)

- **Awareness event**: created when a candidate is `affected` and exploited (KEV / EUVD exploited flag), or when an incident is logged manually. Awareness time is the time the pipeline first had both facts (or the replay clock's time).
- **Clocks** (UTC): early warning = awareness + 24h; notification = awareness + 72h; final report = corrective measure available + 14 days (vulnerability) or notification + 1 month (severe incident). States: pending, drafted, approved, overdue.
- **Drafts**: JSON + Markdown/HTML matching the information the CRA (Art. 14) and Commission guidance ask for at each stage. The field list is derived in M5-01 from the regulation and published guidance and stored as a JSON Schema in `cra/schema/`, with the source cited per field. Fields auto-filled from SBOM, triage, device fleet (which firmware versions are deployed, from telemetry) and fix status.
- **Approval**: a person approves each draft in the dashboard (local single-user auth). Nothing is ever transmitted; the "submit" button exports a file and logs it.
- **Audit log**: append-only table where each entry stores the SHA-256 of the previous entry; a verify command proves the chain is intact.

### 4.5 Replay (M6)

A frozen, steppable clock plus dated snapshots of feed data let the pipeline "live through" a past period against firmware pinned to an older Pico SDK, then through the SDK upgrade. Snapshots are built from historical advisory dates (published / modified / KEV dateAdded), not by guessing.

### 4.6 Machine health and shift notes (M7–M8)

- Sampling: IMU at a fixed rate (e.g. 1.6 kHz on LSM6DSOX/ADXL345 class parts), windows of N samples, features: RMS per axis, peak, crest factor, energy in 4–8 FFT bands, dominant frequency; BME280 ambient every minute.
- Model: trained on the owner's recordings (HUMAN-07) of a USB fan in normal and induced-fault states (tape weight imbalance, partial blade obstruction, loosened mount). Output: anomaly score + top contributing features. Thresholds chosen on a validation split.
- Messages: JSON over MQTT with schema version, device id, firmware version and build id, so telemetry also tells Assure which firmware is deployed in the "fleet".
- Notes: the facts builder turns a shift's events into a small JSON of facts (counts, times, top features, changes vs previous shift). The template writer always works. The optional language-model writer receives only those facts and must return text whose every number appears in the facts; the checker rejects any note that fails, and the template note is used instead.

### 4.7 Update path (M9)

- Each release produces a manifest (version, build id, SHA-256, SBOM digest) signed with an Ed25519 key held by the owner (HUMAN-10). CI signs only if the key is provided as a secret; otherwise the job produces an unsigned manifest and says so.
- Firmware verifies the manifest signature before accepting an update image (software verification, A/B partition layout using the RP2350 partition table). No OTP writes, no secure-boot enablement.
- Delivery over USB first; OTA with rollback is the stretch goal.

## 5. Security model (write up in `docs/security/threat-model.md` in M1)

Assets: device credentials, signing key, telemetry integrity, report drafts. Main threats: credential leakage from repo or firmware image, spoofed telemetry, tampered update, tampered audit log. Controls: secrets only in an untracked header or provisioning step; per-device client certificates (stretch), TLS to broker; signed manifests; hash-chained audit log. Publish a vulnerability disclosure policy (`SECURITY.md`) modelled on what PSTI and the CRA expect.
