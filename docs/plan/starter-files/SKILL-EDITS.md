# Edits to the kit's skills

Apply these to the copies in `.agents/skills/` after copying the kit. Keep everything else as it is.

## create-issue
- Labels table: add rows for `human-required` (title `chore: human step HUMAN-nn …`, template `.github/ISSUE_TEMPLATE/human_step.md`), `security`, `firmware`, `platform`, `evaluation`, and milestone labels `M0`–`M10`.
- Step 4: replace "Ask before creating a new label" with "Create a missing label only if it is in the AGENTS.md label list, or record why in docs/decisions.md".
- Rules: titles keep the conventional prefix, lowercase, no full stop, ≤72 chars.

## ship-change
- Phase 2 examples, past tense: `fix: refreshed token before expiry instead of after 401`, `feat: added retry with backoff to network client`, `test: covered empty rubric in grading service`.
- Phase 3: add step "If anything under firmware/ changed, run `make sbom` and commit changes to firmware/sbom/expected/."
- Phase 5, replace the merge rule with: "Merge when CI passes, the code-review skill has no unresolved blocking findings, and the PR does not need a HUMAN step: `gh pr merge <n> --squash --delete-branch`. Then update STATUS.md."
- Never list: replace "tell the user immediately" with "open a human-required issue (without the secret value) and stop work on that branch".

## code-review
- Section 2, add item 8 "Repo-specific" with the eight checks listed in docs/plan/02-kit-adaptation.md.
- Section 5: keep `event: "COMMENT"` (own PRs can't be approved by their author).

## write-tests
- Replace the Python example with a clock test, e.g.:
  ```python
  def test_early_warning_deadline_crosses_dst_change():
      aware = datetime(2027, 3, 27, 23, 30, tzinfo=UTC)

      clock = Clocks.for_exploited_vulnerability(aware)

      assert clock.early_warning_due == datetime(2027, 3, 28, 23, 30, tzinfo=UTC)
  ```
- Add a C example with Unity for a host-built module (e.g. `test_rms_of_constant_signal_equals_value`).

## ui-implementation
- No change.
