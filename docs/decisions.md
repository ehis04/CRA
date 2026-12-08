# Decisions

One entry per decision the kit would otherwise have asked about. Newest at the bottom.

## D-0001 — 2026-12-05 — Adopted the repo agent kit with project overrides
Context: autonomous development; owner involved only at HUMAN steps.
Options: kit defaults; kit with overrides in docs/plan/02-kit-adaptation.md.
Decision: kit with overrides (past-tense commits, decide-and-record instead of ask-first, self-merge on green CI + review).

## D-0002 — 2026-12-05 — Used Development as default branch and needs-human label
Context: repository is configured with `Development` as default branch (`main` is protected for releases) and `needs-human` requested for HUMAN-xx issues.
Options: target `main` as in generic plan docs; target `Development` and use `needs-human` label.
Decision: branch from and open PRs into `Development`, reserve `main` for releases, and label HUMAN-xx issues with `needs-human`.

## D-0003 — 2026-12-05 — Re-verified regulatory sources, feed endpoints, and licences (M0-06)
Context: M0-06 requires re-checking every source in `docs/plan/01-project-brief.md` and `docs/plan/04-data-and-licensing.md` before building.
Options: proceed with unverified URLs/notes; verify live HTTP responses and record differences.
Decision: verified all 7 regulatory/prior-art URLs in `01-project-brief.md` (HTTP 200), CISA KEV JSON (HTTP 200), NVD API 2.0 (`services.nvd.nist.gov/rest/json/cves/2.0`, HTTP 200), OSV (`api.osv.dev/v1/query`, POST endpoint), and EUVD (`/api/lastvulnerabilities` HTTP 200; `/api/vulnerabilities?size=1` returned 404, so M3-04 will use `/api/lastvulnerabilities`, `/api/exploitedvulnerabilities`, and `cku-heise/euvd-api-doc` endpoints with graceful fallback). Component licences in `04-data-and-licensing.md` remain the expected oracle and will be verified directly from submodule licence files in M1-01/M2-03.

## D-0004 — 2026-12-05 — Chose Pico SDK 2.3.1 as the pinned firmware SDK tag
Context: M0-06 requires selecting the latest stable Pico SDK tag for M1-01.
Options: pin 2.3.0 (referenced as July 2026 in `03-architecture.md`); pin 2.3.1 (released 2026-09-04).
Decision: pin `2.3.1` as the latest stable release of `raspberrypi/pico-sdk`.

## D-0005 — 2026-12-08 — Added pydantic and paho-mqtt to platform dependencies
Context: M1-05 requires schema-validated MQTT heartbeat publishing in `shiftnote.sim`.
Options: raw `json` + `socket`; `pydantic` + `paho-mqtt` per `docs/plan/03-architecture.md`.
Decision: added `pydantic>=2.9` and `paho-mqtt>=2.1` to `platform/pyproject.toml`.
