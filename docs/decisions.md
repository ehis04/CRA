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
