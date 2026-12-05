# 10 — Risks and safety rules

## 1. Hard rules (never break)

1. **No real regulatory submissions.** The pipeline never connects to ENISA's Single Reporting Platform, a CSIRT or any authority. "Submit" exports a file. A test enforces no outbound calls from `cra/`.
2. **No OTP or secure-boot fuse programming.** RP2350 OTP writes are permanent and can brick a board. `picotool otp` is denied in settings; no code or doc tells anyone to run it.
3. **No secrets in git.** Wi-Fi credentials, certificates, API keys and the signing key live in gitignored files or CI secrets. Run a secrets scan (e.g. gitleaks) in CI.
4. **No mains power.** Test machinery is low-voltage (USB fan). No current clamps on mains cables, no wiring instructions involving mains.
5. **No publication of new vulnerabilities.** Possible new findings go to HUMAN-13.
6. **No claims of compliance or legal advice.** README and write-up say it's a simulation of a manufacturer's process.
7. **No mention of AI/agents** in commits, PRs, issues, code or project docs.

## 2. Risks

| Risk | Likelihood | Impact | Mitigation |
|---|---|---|---|
| A Pico SDK SBOM tool appears upstream or from a vendor during the project | Medium | Medium | Re-check prior art at M0-06 and M10; the differentiator is compile-set + config-aware triage + reporting, not SBOM alone; compare against any new tool |
| EUVD API changes or blocks requests (undocumented API) | Medium | Low | Cache, fixtures, graceful degradation; OSV/NVD/KEV still work |
| Not enough real advisories for a convincing replay | Low–Medium | High | M6-01 chooses the window from data; widen to more components or SDK versions; be honest about counts |
| Triage rules wrong → unsafe dismissals | Medium | High | Rules cite sources; unknown → `under_investigation`; gold set; owner audit; report unsafe dismissals |
| CRA field list misread | Medium | Medium | Derive from regulation text and Commission guidance with citations per field; HUMAN-11 review; state limits |
| Hardware delayed or broken | Medium | Medium | M0–M6 need no hardware; simulator; two boards; Debug Probe |
| Toy machine data not representative | High | Low | Say so plainly; focus claims on the pipeline and method |
| Model writer invents facts in notes | Medium | Medium | Facts-only input, number checker, template fallback, evaluation |
| Scope creep (OTA, fleet, multi-tenant) | High | Medium | Stretch goals are marked; finish M0–M10 first |
| Running cost (API, CI minutes) | Low | Low | Caching, nightly not hourly refresh, spend caps from the owner |
| Windows-specific friction for the owner (hooks, symlinks, flashing) | Medium | Low | Kit SETUP §8 notes; flashing by drag-and-drop UF2; one-page Windows guide |
| Licence mistakes in SBOM (non-standard cyw43/BTstack terms) | Medium | Medium | Read actual licence files; `LicenseRef-*` with text; note RP-only grants |
