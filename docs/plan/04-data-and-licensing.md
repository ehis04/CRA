# 04 — Data and licensing

Verify every licence and term below at M0-06 and record the result (date checked, link) in `docs/decisions.md`. If a term has changed, follow the current terms and note the change.

## 1. Vulnerability data

| Source | Access | Use | Terms to respect |
|---|---|---|---|
| OSV (osv.dev) | Public API, no key | Primary match by purl/ecosystem and git commit ranges | Data is aggregated from many sources; check per-source licence in the OSV data (most CC-BY 4.0); attribute in README |
| NVD API 2.0 | Public; API key optional (raises rate limit) — **HUMAN-08** | CPE-based matching, CVSS | Must display the NVD notice ("This product uses the NVD API but is not endorsed or certified by the NVD") |
| EUVD (ENISA) | Public read API, `https://euvdservices.enisa.europa.eu/api/` (endpoints include `/vulnerabilities`, `/exploitedvulnerabilities`, `/criticalvulnerabilities`, `/lastvulnerabilities`, `/enisaid`) | EU identifiers, exploited flag, EU perspective | No official API docs at time of writing; use a clear custom User-Agent, low request rate, cache everything; check ENISA's reuse terms |
| CISA KEV catalogue | Public JSON | Known-exploited flag and `dateAdded` for replay | Public domain/CC0; attribute |
| Upstream advisories and fix commits (Mbed TLS, lwIP, TinyUSB, BTstack, cyw43-driver, Pico SDK) | Public web/git | Source for triage rules | Link every rule to its source |

Rules:
- Tests never hit the network. All tests use recorded fixtures in `platform/tests/fixtures/`, refreshed by a script.
- Respect rate limits; the feeds client enforces them centrally.
- Store only public advisory data. No personal data in this pipeline.

## 2. Firmware components (what the SBOM will list)

Licences to confirm at M0-06 from the component's own licence file at the pinned version:

| Component (via Pico SDK) | Expected licence | Note |
|---|---|---|
| Pico SDK | BSD-3-Clause | |
| lwIP | BSD-3-Clause | |
| Mbed TLS | Apache-2.0 OR GPL-2.0-or-later (dual) | Record as an SPDX expression |
| TinyUSB | MIT | |
| cyw43-driver | Raspberry Pi/Infineon licence permitting use on RP-series chips | Non-standard licence: record as `LicenseRef-cyw43` with the text |
| BTstack | BlueKitchen licence; Raspberry Pi holds a licence covering RP2040/RP2350 use | Non-standard; record as `LicenseRef-btstack`; note the RP-only grant. Include only if Bluetooth is compiled in (it should not be by default, which is itself a nice SBOM/triage demonstration) |
| Unity (tests only) | MIT | Not in the firmware image; list in a separate dev SBOM if at all |

The SBOM generator's licence detection must read the actual licence files; the table above is the expected answer used as a test oracle, not a hard-coded mapping.

## 3. Machine and sensor data

- All machine data is recorded by the owner on their own bench (HUMAN-07), from a USB fan or similar low-voltage device. No third-party or workplace data.
- Raw recordings stay out of git (`data/raw/` is gitignored). A small, anonymous, documented subset (a few minutes per class) is committed under `data/fixtures/` for tests and published under CC-BY 4.0 if the owner agrees at HUMAN-14.
- Recording protocol (written by the developer in M7-01): sample rate, mounting, duration per class, induced faults, labelling file format, and how sessions are split into train/validation/test **by session**, never by window, to avoid leakage.

## 4. Language-model use in the product (shift notes)

- Optional. Off by default; the template writer is the default.
- Only the facts JSON leaves the machine. No raw telemetry, no device identifiers beyond an anonymous id.
- Spending cap set by the owner (HUMAN-09). Default provider-agnostic interface; the key lives in an environment variable, never in the repo.
- Product documentation may describe this feature plainly ("an optional language-model writer"). This is a product feature, which is different from the rule that project docs, commits and code never mention how the code was produced.

## 5. Project licence

Recommend **Apache-2.0** for the repository (patent grant, common in embedded and security tooling, compatible with Mbed TLS's Apache option). Confirm at HUMAN-01.
