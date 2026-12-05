# 05 — Roadmap

Rough durations assume one developer working steadily; treat them as sizing, not deadlines. **M0–M6 need no hardware** beyond CI builds, so the CRA core can be finished while the kit is in the post. M7 onward needs the board on the bench.

| ID | Milestone | Needs hardware? | Size | Depends on | Human steps that unblock it |
|---|---|---|---|---|---|
| M0 | Repo bootstrap and kit adaptation | No | 1–2 days | — | HUMAN-01, HUMAN-02 |
| M1 | Firmware foundation, CI build, simulator, threat model | No (flash in M7) | 1 week | M0 | — |
| M2 | Build-time firmware SBOM + ground truth + baselines | No | 1.5 weeks | M1 | — |
| M3 | Vulnerability feeds and matching | No | 1 week | M2 | HUMAN-08 (optional) |
| M4 | Build-aware triage and VEX | No | 1.5 weeks | M3 | HUMAN-12 (gold-set audit, before results are published) |
| M5 | CRA reporting workflow, approval, audit log | No | 1 week | M4 | — |
| M6 | Historical replay demo | No | 1 week | M5 | — |
| M7 | Machine-health sensing and on-device anomaly detection | **Yes** | 2 weeks | M1 | HUMAN-04, HUMAN-05, HUMAN-06, HUMAN-07 |
| M8 | Shift-note narrator and dashboard | Partly (sim works) | 1 week | M7 (sim: M1) | HUMAN-09 (optional) |
| M9 | Signed releases and update path | Yes for on-device verify | 1.5 weeks | M2, M7 | HUMAN-10 |
| M10 | Evaluation, write-up, demo, portfolio release | Yes for demo | 1 week | M2–M9 | HUMAN-11, HUMAN-14, HUMAN-15 |

## Exit criteria

**M0 — Bootstrap.** Kit applied and adapted per `02`; hooks active; labels and milestones created; backlog issues M1–M10 created from `06-backlog.md`; plan copied to `docs/plan/`; `STATUS.md`, `docs/decisions.md`, `docs/human-steps.md` exist; facts in `01`/`04` re-verified.

**M1 — Firmware foundation.** `make firmware` builds `shiftnote.uf2` for `pico2_w` locally and in CI with a pinned SDK; heartbeat + version/build-id message over MQTT/TLS works in the simulator path; host unit tests run in CI; `docs/security/threat-model.md` and `SECURITY.md` written.

**M2 — SBOM.** `shiftnote sbom` produces deterministic CycloneDX 1.6 and SPDX 2.3 files that validate; hand-built ground truth exists for at least three configurations (minimal, Wi-Fi+TLS, Wi-Fi+TLS+Bluetooth) and two SDK versions; Syft, Trivy and ScanCode baselines run; first completeness results recorded.

**M3 — Feeds.** OSV, NVD, EUVD and KEV clients with caching and fixtures; normalised advisory store; matching produces candidates with reasons for every SBOM component; nightly CI job refreshes the cache (no network in tests).

**M4 — Triage.** Evidence collection from compile set, config headers and linker map; rule format and ≥ 20 rules written from upstream sources; VEX output validates; gold set of hand-triaged candidates exists (≥ 40) with a precision/recall report.

**M5 — Reporting.** Clocks with tests across DST and month boundaries; schema-driven drafts for early warning, notification and final report; approval flow in the dashboard; hash-chained audit log with a verify command; there is no code path that sends data externally.

**M6 — Replay.** Scenario files that pin firmware to an older Pico SDK and step a frozen clock through real advisory dates; scripted end-to-end run produces clocks, drafts, VEX and, after the SDK upgrade, the final report; a time-to-draft metric is recorded.

**M7 — Machine health.** Real board reads IMU + BME280; features computed on-device match the Python reference within tolerance; model trained on owner-recorded data and exported to C; on-device anomaly events published; evaluation on held-out sessions recorded.

**M8 — Notes.** Facts builder, template writer, optional model writer and number checker; dashboard pages for machines, events and notes meet the accessibility checklist; note quality evaluated (see `07`).

**M9 — Update path.** Signed manifests on release; firmware verifies signature before accepting an image (A/B partitions, USB delivery); tampered-image test fails safely; SBOM/VEX/final report regenerated on upgrade. Stretch: OTA with rollback.

**M10 — Portfolio.** Evaluation report complete; README, write-up, architecture diagram, demo video script; release `v1.0.0` with all artefacts; owner steps for publishing done.
