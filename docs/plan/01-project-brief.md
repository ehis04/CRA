# 01 — Project brief

## The pitch

Play the part of a small manufacturer selling a connected sensor in the EU, and build the security and product pipeline that manufacturer now needs, around a real device with real firmware. The device does something useful (machine-health monitoring with plain-English shift notes), and the product around it shows how a ten-person hardware company could meet its CRA duties without a security team.

Two strands, one product:

1. **The device (Shiftnote sensor).** A Raspberry Pi Pico 2 W clipped onto a small machine. An accelerometer measures vibration, on-device feature extraction and a small anomaly model flag abnormal behaviour, and events stream over MQTT with TLS. A platform service turns the events into a shift-handover note: what changed, the likely cause, and what to check. This is the "machine-health narrator" idea from the DCU FEC Expo 2026 shortlist, folded in as the device's real use case and buyer.
2. **The CRA pipeline (Shiftnote Assure).** Everything the manufacturer must do for that device:
   - a build-time **firmware SBOM** (CycloneDX and SPDX) for C firmware that has no package manager
   - **vulnerability monitoring** of OSV, NVD, the EU Vulnerability Database (EUVD) and the CISA KEV catalogue against the SBOM
   - **build-aware triage**: decides whether a vulnerability actually affects *this* build (compiled files, config flags) and records the verdict as VEX
   - **CRA reporting workflow**: 24-hour early warning, 72-hour notification and final-report clocks, drafted reports, human approval and a tamper-evident audit log
   - **fix and update path**: rebuilt firmware regenerates SBOM and VEX, drafts the final report, and ships as a signed image

## Why now

- The CRA (Regulation (EU) 2024/2847) reporting obligations have applied since **11 September 2026**. Manufacturers must report actively exploited vulnerabilities and severe incidents through ENISA's Single Reporting Platform, which launched that day. Early warning within 24 hours of becoming aware, a notification within 72 hours, and a final report within 14 days of a corrective measure being available (exploited vulnerabilities) or within one month of the notification (severe incidents). The early warning does not wait for a fix.
- The CRA's main requirements, including SBOM documentation, apply from **11 December 2027**. Small manufacturers have about a year to get ready, with few affordable tools.
- C firmware is the hard case for SBOMs. Syft, Trivy and similar tools work from lock files and package manifests; embedded C copies third-party source folders in with no manifest. PX4 generates SPDX from git submodules, and Zephyr has `west spdx`, but the Pico SDK has no equivalent, and none of these tie the SBOM to which files were actually compiled and which features were switched on.
- The UK's PSTI Act already requires a vulnerability disclosure policy for connected consumer products, so the story holds on both sides of the Irish Sea.

Sources the developer should re-check at the start (M0-06) and cite in the README:
- ENISA, CRA Single Reporting Platform launch: https://www.enisa.europa.eu/news/the-cra-single-reporting-platform-is-launched
- European Commission CRA reporting page: https://digital-strategy.ec.europa.eu/en/policies/cra-reporting
- Ireland NCSC CRA page: https://ncsc.gov.ie/cra/
- PX4 SBOM docs (prior art): https://docs.px4.io/main/en/contribute/sbom
- BSI TR-03183 (SBOM technical guideline): https://www.bsi.bund.de/dok/TR-03183-en
- ENISA SBOM adoption report 2026: https://www.enisa.europa.eu/sites/default/files/2026-06/SBOM%20Adoption%20State%20of%20Play%202026.pdf
- EUVD API (unofficial documentation): https://github.com/cku-heise/euvd-api-doc

## Who it is for

- **Portfolio audience:** product security teams at embedded and IoT companies, DevSecOps roles, CRA-readiness consultancies, and forward-deployed engineering roles at companies selling into regulated hardware.
- **In-story users:** a small manufacturer's engineering lead (security pipeline) and a factory shift supervisor (shift notes).

## The core technical problems (where the portfolio value is)

1. **Compile-set SBOM.** Use the CMake File API (codemodel v2) to learn exactly which source files went into the firmware, map each file to a component (git submodule commit, `git describe`, or a fingerprint of a vendored folder), and emit an SBOM that lists only what is really in the binary.
2. **Build-aware triage.** For each candidate vulnerability, decide affected / not affected using evidence: the vulnerable file was not compiled, the vulnerable feature is disabled in `mbedtls_config.h` / `lwipopts.h` / `btstack_config.h` / `tusb_config.h`, or the vulnerable function is never linked (map file). Emit VEX with a standard justification and the evidence attached.
3. **Clock-correct reporting.** CRA deadlines computed in UTC from the moment of awareness, with drafts whose required fields are pre-filled from the SBOM and triage data, and an audit log that shows who did what and when.
4. **Honest on-device anomaly detection** with a small, explainable model, and a shift note that never states a number the data does not support.

## Scope

**In scope (portfolio version):** everything in milestones M0–M10 (`05-roadmap.md`).

**Non-goals:**
- Not legal advice, and no claim of CRA compliance. A hobby device is not "placed on the market", so the CRA does not apply to it directly. This is a simulation of a manufacturer's process.
- No real submissions to ENISA or any CSIRT.
- No mains-powered machinery, no current clamp on mains cables.
- No hosted multi-tenant SaaS. The platform runs locally or on one small host.
- No secure-boot fuse programming (see hard rules).
- Over-the-air updates with rollback are a stretch goal (M9-05), not a requirement.

## Success looks like

- A firmware release in CI produces: `shiftnote.uf2`, `sbom.cdx.json`, `sbom.spdx.json`, `vex.openvex.json`, and a signed image manifest, on every tag.
- A replay of real historical vulnerability data against an older pinned Pico SDK shows the pipeline flagging real CVEs, dismissing the ones the build rules out (with evidence), starting the clocks and drafting the reports; upgrading the SDK produces the final report.
- Measured results (`07-evaluation.md`) beat Syft/Trivy/ScanCode baselines on SBOM completeness for this firmware, and show the false-alarm reduction from build-aware triage against a hand-checked gold set.
- A working device on the bench, a recorded demo, a README and a write-up a recruiter can read in five minutes.
