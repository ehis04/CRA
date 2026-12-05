# 07 — Evaluation

Every number in the README or write-up must come from a script in the repo that anyone can re-run (`shiftnote eval …`), with inputs committed or documented. No invented, estimated or rounded-up metrics. If a result is weak, report it as it is and explain why.

## 1. SBOM quality (M2)

| Metric | Definition | Compared against |
|---|---|---|
| Component recall | Ground-truth components found / ground-truth components | Syft, Trivy, ScanCode on the same tree |
| Component precision | Correct components reported / components reported (not-compiled components count as false positives) | Same |
| Version accuracy | Components with the exact correct version / components found | Same |
| Licence accuracy | Correct SPDX expression / components found | Same |
| Determinism | Two clean builds produce byte-identical SBOMs | — |
| Field coverage | BSI TR-03183 required fields present | — |

Run across three configurations (minimal, Wi-Fi+TLS, Wi-Fi+TLS+Bluetooth) and at least two Pico SDK versions. Ground truth is built by hand from the source tree and build logs, with the method written down (M2-05).

## 2. Matching and triage (M3–M4)

| Metric | Definition |
|---|---|
| Match precision / recall | Against the gold set of candidates that truly apply to the component and version |
| Triage accuracy | Correct VEX status / gold-set candidates |
| False-alarm reduction | Share of naive version-matched candidates correctly marked `not_affected` with evidence |
| Unsafe dismissals | Candidates marked `not_affected` that the gold set says are affected. **Target is zero; report every one.** |
| Coverage | Share of candidates with a rule (others stay `under_investigation`) |

The gold set is built by the developer from upstream fix commits and advisories, and a sample is audited by the owner (HUMAN-12) to guard against the developer grading their own work. Report the audit agreement rate.

## 3. Reporting workflow (M5–M6)

| Metric | Definition |
|---|---|
| Time to draft | Replay time from an advisory being both matched-affected and exploited to a complete early-warning draft |
| Draft completeness | Required schema fields filled from data / required fields |
| Clock correctness | Property-based tests over random awareness times, including DST and month ends |
| Audit integrity | Tamper tests detected / tamper tests run |

## 4. Machine health (M7)

| Metric | Definition |
|---|---|
| Detection | Precision, recall and F1 for "fault session flagged", on held-out sessions split by session |
| Latency | Time from fault start to event |
| False alarms | Events per hour on normal sessions |
| Footprint | Flash and RAM used by the model and features; inference time per window on device |
| Feature fidelity | Max difference between device and Python reference features |

State clearly that a USB fan with induced faults is a stand-in for industrial machinery.

## 5. Shift notes (M8)

| Metric | Definition |
|---|---|
| Number faithfulness | Notes passing the checker / notes generated (model writer); rejected notes counted |
| Fact coverage | Facts in a fixed checklist mentioned / checklist facts |
| Readability | Flesch reading ease (or similar) per note |
| Human usefulness (optional) | Owner rates 10 notes 1–5 against the template baseline; report as a small sample only |

## 6. Update path (M9)

Signature verification: valid image accepted, tampered image rejected, wrong key rejected, truncated image rejected. Report pass/fail per case.

## 7. Honesty rules

- Report the setup (SDK versions, configs, dates of feed snapshots) next to every result.
- Keep failed experiments in `docs/evaluation/` with a line on what was learned.
- Do not tune thresholds on the test split.
- Baselines run with their documented default settings, plus any reasonable configuration a user would try; record both.
