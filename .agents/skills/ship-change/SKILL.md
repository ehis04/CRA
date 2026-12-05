---
name: ship-change
description: Take a change from issue to a review-ready pull request (branch, commits, checks, push, PR, follow-up after review). Use when starting implementation work on an issue, when work is complete and checks pass, or when the user says "open a PR", "ship this" or "push this".
---

# Ship a change

AGENTS.md (Git workflow section) sets the rules for commit and branch format. This skill is the procedure that applies them.

## Phase 1: Start

1. Make sure there's an issue for the work. If there isn't, use the `create-issue` skill first, then note its number `<n>`.
2. Sync Development: `git switch Development && git pull --ff-only`
3. Create a branch linked to the issue:
   `gh issue develop <n> --name <type>/<kebab-desc> --checkout`
   (fallback: `git switch -c <type>/<kebab-desc>`)
   The type matches the issue: `feat`, `fix`, `refactor`, `chore`, `docs` or `test`. Example: `feat/network-api`.

## Phase 2: Commit as you go

- Commit at each coherent, working step. Avoid both a single giant commit at the end and a string of "wip" commits.
- Stage deliberately with `git add -p` or named paths. Check `git status` before every commit for `.env` files, build output and large files.
- Run the fast checks (lint/typecheck/tests for the files you touched) before each commit.
- Messages follow AGENTS.md. Add an optional body, wrapped at 72 characters, explaining *why*.

  | Good | Bad |
  |---|---|
  | `fix: refreshed token before expiry instead of after 401` | `fixed stuff` |
  | `feat: added retry with backoff to network client` | `feat: Updates.` |
  | `test: covered empty rubric in grading service` | `chore: fixed login bug` (a bug fix is `fix:`) |

## Phase 3: Verify before pushing

1. Run the full checks listed in AGENTS.md (typecheck, lint, full test suite). They must all pass.
   If a failure is unrelated to your change, stop and report it. Don't fix it on this branch; open an issue for it instead.
   If anything under `firmware/` changed, run `make sbom` and commit changes to `firmware/sbom/expected/`.
2. Self-review with `git diff Development...HEAD`. Remove debug logging, commented-out code and unrelated formatting changes. Turn any TODOs into issues.
3. If Development has moved on, run `git fetch && git rebase origin/Development`. Only do this on your own branch, and never rebase a branch someone else is using.

## Phase 4: Open the PR

1. `git push -u origin HEAD`
2. Write the body to `/tmp/pr.md` using `.github/pull_request_template.md`: fill in every section, delete the HTML comments, and remove the Screenshots and Follow-ups sections if they don't apply. Put `Closes #<n>` in the Summary.
   If the template doesn't exist, use these sections: Summary (with `Closes #<n>`) · Changes · How to test · Screenshots (UI only) · Follow-ups.
3. `gh pr create --base Development --title "<conventional title>" --body-file /tmp/pr.md --assignee @me`
   Add `--draft` if it isn't ready for review yet.
   The PR title **must** be a valid Conventional Commit (past-tense summary), because squash-merging turns it into the commit message on `Development`.
4. Run the `code-review` skill on the new PR.

## Phase 5: After review

- Address each finding in a new commit. Don't force-push over commits that have already been reviewed; the squash merge will tidy the history.
- Reply to each review comment, saying what you changed or why you didn't.
- Merge when CI passes, the `code-review` skill has no unresolved blocking findings, and the PR does not need a HUMAN step:
  `gh pr merge <n> --squash --delete-branch`
  Then update `STATUS.md`.

## Never

- Push or force-push to `main` or to any shared branch.
- Skip hooks with `--no-verify`. If the commit-msg or pre-push hook rejects something, fix the message or rename the branch (`git branch -m <type>/<desc>`).
- Add AI/agent attribution, co-author trailers or "generated with" lines to commits, the PR title or the PR body.
- Commit secrets. If one does get committed, open a `needs-human` issue (without the secret value) and stop work on that branch: the secret has to be rotated, because rewriting history alone isn't enough.
