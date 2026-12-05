# AGENTS.md

This file is the source of truth for coding-agent instructions in this repo.
Update it when conventions change. Don't put agent guidance in tool-specific files.

## Project

Shiftnote: a clip-on machine-health sensor (Pico 2 W) with plain-English shift notes, plus the CRA pipeline a small manufacturer needs for it (firmware SBOM, vulnerability feeds, build-aware triage/VEX, reporting clocks and drafts, signed updates).
Stack: C11, Pico SDK (pinned in M1-01), CMake, arm-none-eabi-gcc · Python 3.12, uv, FastAPI, Jinja2 + htmx, SQLite (SQLAlchemy 2, Alembic), pytest.
Plan: `docs/plan/` (read `00-README.md` first). Progress: `STATUS.md`. Owner-only steps: `docs/human-steps.md`.

## Commands

| Task | Command |
|---|---|
| Install | `make setup` |
| Firmware build | `make firmware` (outputs `firmware/build/shiftnote.uf2`) |
| SBOM + VEX | `make sbom` |
| Typecheck | `make typecheck` (`uv run mypy platform/src`) |
| Lint + format | `make lint` (ruff, clang-format check, cppcheck) |
| Test one file | `uv run pytest platform/tests/unit/test_x.py -q` · `ctest --test-dir firmware/build-host -R test_name` |
| Test one case | `uv run pytest platform/tests/unit/test_x.py::test_name` |
| Full suite | `make test` (run before finishing, not while iterating) |
| Everything CI runs | `make ci` |
| Dashboard | `make serve` · device simulator: `make sim` |

(Commands are verified and updated as each milestone adds targets in `Makefile`.)

## Project structure

- `firmware/`: C firmware. See `firmware/AGENTS.md`. `extern/pico-sdk` is a pinned submodule; never edit it.
- `platform/`: Python services and dashboard. See `platform/AGENTS.md`.
- `firmware/sbom/expected/` holds committed expected SBOM/VEX. Regenerate with `make sbom`; never hand-edit.
- `data/raw/` is local-only. Tests use `platform/tests/fixtures/` and `data/fixtures/`.

## Code style

- Follow existing patterns in neighbouring files before inventing new ones.
- Python: type hints everywhere in `src/`; domain errors from `shiftnote.errors`; no network in tests.
- C: no heap allocation after init; every buffer write bounds-checked; fixed-width integer types.
- Comments explain *why*, not *what*.
- Every interactive UI element is keyboard-reachable and has an accessible name.

## Testing

- Every behaviour change ships with a test. Bug fixes start with a failing test.
- While iterating, run only the affected test file. Before finishing, typecheck, lint and the full suite must pass.
- Never delete or skip a failing test to make the suite pass.

## Git workflow

1. Default branch is `Development`; `main` is protected and only receives releases. Branch `type/short-kebab-desc` from `Development`, e.g. `feat/sbom-generator`, `fix/clock-dst-boundary`.
2. Commits: Conventional Commits, **past tense**, lowercase, no full stop, header of at most 72 characters.
   Types: `feat` `fix` `chore` `refactor` `docs` `test` `perf` `build` `ci` `style` `revert`.
   e.g. `feat: implemented cmake file api reader`, `fix: handled dst change in early warning deadline`
3. One logical change per commit. Keep messages short.
4. PRs target `Development`, link their issue (`Closes #N`), and use `.github/pull_request_template.md`. The PR title is a Conventional Commit (it becomes the squash-merge commit).
5. No AI/agent mention or attribution anywhere: commits, PRs, issues, code, comments, docs.

## Boundaries

**Always:** run `make ci` before calling a task done · update `STATUS.md` after each merge · use placeholder data, never real personal data.

**Decide and record** (allowed; add an entry to `docs/decisions.md` and mention it in the PR): adding a dependency · DB schema changes · auth code · refactors over ~5 files · CI/infra changes · merging your own PR once CI is green and `code-review` has no unresolved blocking findings.

**Human only** (open a `needs-human` issue, then continue other work): every HUMAN-nn step in `docs/human-steps.md` — repo creation/access, purchases, flashing hardware, Wi-Fi/broker setup, data recording, API keys, signing keys, legal wording, going public, demo recording, disclosure of new vulnerabilities.

**Never:** submit anything to ENISA or any authority · program OTP fuses or enable secure boot (`picotool otp`) · wire anything to mains · commit secrets, `secrets.h`, keys or `.env` · force-push or rewrite shared history · push to `main` · skip hooks with `--no-verify` · edit `extern/` or generated files · disable a lint rule or test to make it pass · publish details of a new, undisclosed vulnerability.

## When unsure

| Situation | Do this |
|---|---|
| Requirement is ambiguous | Choose the most reasonable reading, record it in `docs/decisions.md`, continue |
| Existing code contradicts this file | Follow this file and fix or log the conflict |
| A fix needs a new dependency | Add it, record why in `docs/decisions.md` |
| Task is bigger than expected | Split the issue (`create-issue`), write the plan in the issue, continue |
| Blocked on a HUMAN step | Open the hand-off issue, move to the next unblocked ticket |
| A regulatory fact is uncertain | Cite the source you used; never state it without one |

## Working efficiently

- Search (`rg`, grep) before opening files, and read only the parts you need.
- For tasks touching 3+ files, write a short plan in the issue first.
- When reporting command output, show only the failures and the relevant lines.

## More detail

- Procedures (skills, in `.agents/skills/`): `create-issue`, `ship-change`, `code-review`, `write-tests`, `ui-implementation`
- Design system: `docs/design-system.md`
- Nested guides: `firmware/AGENTS.md`, `platform/AGENTS.md`
- Plan pack: `docs/plan/`
