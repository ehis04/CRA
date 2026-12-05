# 09 — Autonomous workflow

## 1. Operating model

The developer has full control of development: planning tickets, writing code and tests, opening, reviewing and merging pull requests, cutting releases and writing documentation. The owner is involved only at HUMAN-nn steps (`08-human-steps.md`). The repo agent kit's skills are the procedures; this file is how they are strung together.

## 2. The loop

1. Read `STATUS.md`, `docs/human-steps.md` and open issues. Pick the next unblocked ticket in milestone order.
2. If the ticket is HUMAN-gated and the step isn't done, make sure its hand-off issue exists, then pick the next unblocked ticket.
3. `ship-change` Phase 1: branch `<type>/<short-kebab-desc>` from an up-to-date `main`.
4. Implement with tests (`write-tests`; `ui-implementation` for dashboard work). Commit at each working step.
5. `ship-change` Phase 3: full checks (`make ci`), self-review of the diff, SBOM regenerated if firmware changed.
6. Open the PR with the kit template, `Closes #n`, the Checks section filled.
7. Run `code-review` in a fresh context. Fix blocking findings in new commits; reply to each finding.
8. Merge (squash, delete branch) when: CI green, no unresolved blocking findings, and the PR doesn't need a HUMAN step.
9. Update `STATUS.md` (and `docs/decisions.md` if a decision was made). Next ticket.

At the end of each milestone: check its exit criteria in `05-roadmap.md`, write a short milestone note in `STATUS.md`, and tag a pre-release (`v0.<milestone>.0`) if firmware changed.

## 3. Git conventions

- **Branches:** `<type>/<short-kebab-desc>`, e.g. `feat/sbom-generator`, `fix/clock-dst-boundary`, `docs/threat-model`. Enforced by `.githooks/pre-push`.
- **Commits:** Conventional Commits, **past-tense** summary, lowercase, no full stop, header ≤ 72 characters. Short and to the point.
  - `feat: implemented cmake file api reader`
  - `fix: handled dst change in early warning deadline`
  - `test: added tampered image rejection case`
  - `chore: pinned pico sdk to 2.2.0`
  Types: `feat fix chore refactor docs test perf build ci style revert`. Enforced by `.githooks/commit-msg`.
- **PR titles:** same format (they become the squash commit on `main`); checked by `pr-title.yml`.
- **No mention of AI, assistants or agents** in commits, PR titles/bodies, issues, code, comments, README or project docs. No co-author trailers, "generated with" lines or session links. The commit hook blocks the common forms; the rule covers everything else too. (The kit's own instruction files are the only exception, by design.)
- Never push to `main`, force-push shared history, or use `--no-verify`.

## 4. Decisions

Anything the kit would have asked about (new dependency, schema change, auth code, big refactor, infra) is decided by the developer and recorded:

```
## D-0007 — 2027-01-12 — Used SQLite with Alembic instead of Postgres
Context: single-user local platform, < 1 GB data expected.
Options: SQLite; Postgres in compose.
Decision: SQLite; revisit if write contention appears in telemetry ingest.
```

Reference the decision id in the PR body.

## 5. Definition of done (per ticket)

- Acceptance criteria met and ticked in the issue.
- Tests added and meaningful (sabotage check from `write-tests` done for new logic).
- `make ci` passes locally and in CI: lint, typecheck, host firmware tests, platform tests, firmware build, SBOM diff.
- Docs updated where behaviour changed (README section, `docs/messages.md`, evaluation notes).
- No secrets, no AI mentions, no placeholder text.
- `STATUS.md` updated after merge.

## 6. When to stop

Stop and hand off (hand-off issue + `STATUS.md` note) only when:

- a HUMAN-nn step is needed and no unblocked tickets remain;
- something would break a hard rule (`10-risks.md` §1);
- a secret is found committed: stop, record it in a `human-required` issue without the secret's value, and do not try to fix it by rewriting history alone (the owner must rotate it);
- a possible new upstream vulnerability is found (HUMAN-13);
- costs would exceed the caps the owner set (API spend, CI minutes).

Ambiguity alone is not a reason to stop: choose the most reasonable reading, record it, continue.

## 7. Hand-off issue format (`.github/ISSUE_TEMPLATE/human_step.md`)

```
Title: chore: human step HUMAN-05 flash and wire the board
Labels: human-required, M7

## What you need to do
1. …(numbered, copy-paste commands, links)
## Why
Unblocks M7-02 … M7-06.
## Time needed
About 20 minutes.
## How to tell me it's done
Comment "done" with the serial output, or tick the box below.
- [ ] Done
## Meanwhile
Work continues on M8-01, M8-02 using the simulator.
```

## 8. Reporting to the owner

`STATUS.md` is the single place to look. Keep it to one screen:

```
# Status
Milestone: M4 Build-aware triage (3 of 6 tickets done)
Waiting on you: HUMAN-12 (audit 20 triage verdicts, ~30 min) → #41
Last merged: fix: handled empty version ranges in matcher (#57) …
Next: M4-04 verdict engine, M4-05 vex output, M4-06 gold set
Results so far: SBOM recall 0.97 vs Syft 0.41 (see docs/evaluation/report.md)
```
(The numbers above are layout examples only, not expected results.)
