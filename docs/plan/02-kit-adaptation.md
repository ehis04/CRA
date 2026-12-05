# 02 — Adapting the repo agent kit

The repository is built on the owner's repo agent kit (`repo-agent-kit/`). **Read every file in the kit first**, including `SETUP.md`, all five skills, both hooks, the templates, `nested-examples/` and `global/`. Then follow `SETUP.md` sections 2–7, with the project-specific changes below. Drafts of the adapted files are in `starter-files/`.

## 1. Decisions that override kit defaults

These come from the owner's standing preferences and from the autonomous way this project runs. Where the kit and this section disagree, this section wins.

| Kit default | Change for this project | Why |
|---|---|---|
| Commit and issue titles in **imperative** mood (`feat: add retry logic`) | **Past tense** summary: `feat: implemented retry logic`, `fix: handled expired token`, `chore: updated pico sdk to 2.2.0` | Owner's preference. The hooks and `pr-title.yml` only check type, lowercase start, no full stop and ≤72 chars, so they need no change. Update every example in `AGENTS.md`, `ship-change` and `create-issue`. |
| `global/AGENTS.md` and `AGENTS.md` "Ask one clarifying question when ambiguous" | Pick the most reasonable reading, record it in `docs/decisions.md`, continue | Autonomous workflow. The owner is only involved at HUMAN steps. |
| "Task is bigger than expected: stop, summarise a plan, wait for approval" | Write the plan into the issue or `docs/decisions.md` and carry on | Same |
| Boundaries "Ask first" list (dependencies, schema, auth, large refactors, merging, infra) | Becomes "**Decide and record**": allowed, but each one needs a one-paragraph entry in `docs/decisions.md` and a mention in the PR. The new "Ask first" list contains only the HUMAN-nn steps. | Same |
| `ship-change` Phase 5: merge only when "the user has said go ahead" | Merge your own PR with `gh pr merge <n> --squash --delete-branch` once: CI is green, the `code-review` skill (fresh context) reports no unresolved blocking findings, and the PR does not touch a HUMAN-gated area | Same |
| `.claude/settings.json`: `gh pr merge *` is in `ask` | Move it to `allow`. Add the safety denies listed below | Same |
| `create-issue`: "Ask before creating a new label" | M0 creates the label set below; after that, creating labels is allowed if recorded | Labels drive the backlog |
| `SETUP.md` §3 Option A vs B (commit agent files or keep local) | **Option A (commit)** recommended, pending owner confirmation in **HUMAN-01** | Cloud runs start from a fresh clone and need the instructions in the repo. All other docs, code, commits and PRs still never mention AI or agents. |
| `docs/design-system.md` placeholders | Fill in a small, real token set for the dashboard (see `starter-files/docs/design-system.md`) | This repo has a UI |

## 2. File-by-file

| Kit file | Action |
|---|---|
| `repo/AGENTS.md` | Replace every section using `starter-files/AGENTS.md`. Fill the Commands table only with commands you have actually run (SETUP §4 rule). Keep it to 100–150 lines. |
| `repo/CLAUDE.md` | Copy unchanged (`@AGENTS.md`). |
| `nested-examples/api/AGENTS.md` | Use as the pattern for **`platform/AGENTS.md`** (Python services: SBOM, triage, reporting, telemetry, notes, dashboard). Draft in starter-files. |
| `nested-examples/web/AGENTS.md` | Its conventions fold into `platform/AGENTS.md` (dashboard section); no separate `web/`. |
| *(new, same pattern)* | **`firmware/AGENTS.md`** for the C firmware (no heap after init, bounds checks, host tests, never touch OTP). Draft in starter-files. |
| `.agents/skills/create-issue` | Labels table: `enhancement`, `bug`, `chore`, `documentation`, plus `human-required`, `security`, `firmware`, `platform`, `evaluation`, `M0`…`M10`. Past-tense title examples. Add a "human-required" row pointing to the hand-off template in `.github/ISSUE_TEMPLATE/human_step.md`. |
| `.agents/skills/ship-change` | Past-tense examples. Phase 3: add "if `firmware/` changed, run `make sbom` and commit any change to `firmware/sbom/expected/`". Phase 5: autonomous merge rule from the table above. Add "update `STATUS.md`" after merge. |
| `.agents/skills/code-review` | Add repo-specific review points to section 2: (1) no secrets or credentials in firmware or config; (2) every buffer write in C is bounds-checked, no heap allocation after init; (3) SBOM output is deterministic (sorted, no timestamps except the metadata field), and fixtures are updated; (4) every VEX `not_affected` verdict carries a justification and evidence; (5) all CRA deadline maths is in UTC with tests at DST boundaries; (6) no code path can submit a report externally; (7) shift notes contain no number that is not in the source event data; (8) no mention of AI/agents in code, docs or messages. |
| `.agents/skills/write-tests` | Replace the example with a pytest example from `platform/tests/` (e.g. clock deadline test) and add a short C example using Unity for host-built firmware logic. Keep the sabotage check. |
| `.agents/skills/ui-implementation` | Keep (dashboard). |
| `.claude/settings.json` | Allow: `make *`, `uv run *`, `cmake *`, `ctest *`, `gh issue *`, `gh pr *`, `gh label *`, `gh release view *`. Move `gh pr merge *` to allow. Deny additionally: `Read(./secrets/**)`, `Read(./**/*.pem)`, `Read(./**/*.key)`, `Read(./firmware/config/secrets.h)`, `Bash(picotool otp *)`, `Bash(picotool reboot -u *)`. Keep attribution off. Draft in starter-files. |
| `.githooks/commit-msg`, `.githooks/pre-push` | No change. Types stay in sync with the kit. |
| `.github/workflows/pr-title.yml` | No change. |
| `.github/pull_request_template.md` | Add a "Checks" section: SBOM regenerated (y/n/n.a.), security-relevant change (y/n), HUMAN step touched (id or none), decisions recorded (link). Draft in starter-files. |
| `.github/ISSUE_TEMPLATE/*` | Keep both. Add `human_step.md` (draft in starter-files). |
| `docs/design-system.md` | Fill with the dashboard tokens in starter-files. |
| `scripts/setup-agent-kit.sh` | No change. On Windows (owner's machine) follow SETUP §8: copy `.agents/skills` into `.claude/skills` if symlinks are unavailable. |
| `global/*` | Machine-wide; not copied into the repo. **Note for the owner:** `global/AGENTS.md` still says "imperative mood"; the repo's AGENTS.md overrides it, but the owner may want to change the global copy to past tense too (optional, listed under HUMAN-01). |
| `SETUP.md` §6 `.gitignore` | Merge the kit list, plus: `build/`, `firmware/build*/`, `*.uf2`, `*.elf`, `*.bin` (release artefacts come from CI), `firmware/config/secrets.h`, `keys/`, `*.pem`, `*.key`, `data/raw/`, `.venv/`, `platform/.cache/`. |
| `SETUP.md` §7 repo settings | Squash-only, delete branch on merge, squash message = PR title. Run with `gh repo edit` if the token allows; otherwise it is part of HUMAN-02. |

## 3. Extra files this project adds (not in the kit)

- `STATUS.md` — one-screen progress page: current milestone, last 5 merged PRs, open HUMAN steps, next 3 tickets. Updated after every merge.
- `docs/decisions.md` — numbered decision log (date, decision, options considered, reason). Every "decide and record" item lands here.
- `docs/human-steps.md` — copy of `08-human-steps.md`, with a status column kept current.
- `docs/plan/` — copy this whole plan pack into the repo in M0-02 so the plan lives with the code and fresh clones have it. Rename nothing; it is the reference. Like the kit's instruction files, it is a working file for the build process; it goes under the same Option A/B choice as `AGENTS.md` (HUMAN-01). README, write-up and all other project docs never mention how the code was produced.

## 4. Things that must stay in sync (kit SETUP §5, plus ours)

- Commit types: `AGENTS.md`, `.githooks/commit-msg`, `.githooks/pre-push`, `.github/workflows/pr-title.yml` (and the owner's `global/AGENTS.md`).
- Past-tense examples: `AGENTS.md`, `create-issue`, `ship-change`.
- Label list: `create-issue` table and the labels created in M0.
- Skill names: AGENTS.md "More detail" list and cross-references between skills.
