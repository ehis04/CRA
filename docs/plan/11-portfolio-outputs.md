# 11 — Portfolio outputs

## 1. Repository README (written in M10-02, kept honest throughout)

1. One-paragraph pitch and a 20-second GIF of the dashboard during a replay.
2. Why now: CRA reporting since 11 September 2026, main obligations from 11 December 2027, with sources.
3. What it does: device, SBOM, feeds, triage/VEX, reporting, update path, shift notes.
4. Results table straight from `docs/evaluation/report.md`, with setup and dates.
5. Architecture diagram (Mermaid or SVG).
6. Quick start: simulator only (no hardware), then with hardware.
7. Limits and disclaimers: simulation of a manufacturer's process; not legal advice; no compliance claim; no real submissions; USB fan stand-in.
8. Data sources and attributions (NVD notice, OSV, EUVD, KEV), licence.

No mention of how the code was produced.

## 2. Write-up (≈1,500 words, `docs/writeup.md`, published by the owner at HUMAN-14)

"Making a C firmware SBOM that tells the truth, and what a small manufacturer needs for the CRA's 24-hour clock." Problem, approach (compile set, config-aware triage), replay story, results with baselines, what didn't work, what a real manufacturer would still need.

## 3. Demo video (3–4 min, HUMAN-15)

Shot list: device on the bench with the fan → induced fault → event and shift note on the dashboard → switch to Assure → replay: advisory appears, two dismissed with evidence, one affected and exploited → clock starts → draft early warning → approve and export → SDK upgrade → new SBOM, VEX and final report → signed update accepted, tampered image rejected.

## 4. Release artefacts (v1.0.0)

`shiftnote.uf2`, `sbom.cdx.json`, `sbom.spdx.json`, `vex.openvex.json`, signed `manifest.json`, evaluation report, fixture dataset (if approved).

## 5. CV entry (owner's format: two bullets, stack on its own line, short sentences)

Draft to be finalised with real numbers in M10:

**Shiftnote — CRA-ready connected sensor**
- Built a build-time SBOM and vulnerability triage pipeline for Pico firmware written in C. It found <X>% of real components against <Y>% for Syft and cut false alarms by <Z>% with evidence-backed VEX.
- Simulated the EU Cyber Resilience Act reporting process with 24-hour, 72-hour and final-report clocks. A historical replay drafted reports for real exploited vulnerabilities and shipped a signed fix.
Stack: C, Pico SDK, RP2350, MQTT/TLS, Python, FastAPI, SQLite, CycloneDX, SPDX, OpenVEX, GitHub Actions.

Placeholders `<X>`, `<Y>`, `<Z>` are filled only from the evaluation report.

## 6. Interview story

"I picked a regulation whose reporting rules went live in September 2026 and built the part small hardware companies can't afford: knowing what's really in C firmware, whether a new vulnerability actually affects it, and getting a report drafted inside 24 hours."
