---
name: code-review
description: Review a pull request or local diff for correctness, security, tests and maintainability, then post the review to GitHub. Use after a PR is opened, when the user asks to review a PR or branch, or before merging.
# Claude Code only: run in a separate context so the review isn't biased by the
# session that wrote the code. Other tools ignore this field.
context: fork
---

# Code review

The goal is to find the problems that matter, explain them well enough to fix, and say plainly when a change is good. Two real findings are worth more than fifteen nits.

## 1. Gather context

- `gh pr view <n> --json title,body,headRefOid,files,closingIssuesReferences`
- The linked issue: `gh issue view <issue>`. Its acceptance criteria are what you review against.
- `gh pr diff <n>` (for a local branch: `git diff Development...HEAD`)
- Read each changed file **in full**, not just the diff hunks. Also read the callers of any changed function.
- `gh pr checks <n>`: note any failing CI.

## 2. Review in priority order

1. **Does it meet the issue?** Go through each acceptance criterion.
2. **Correctness:** edge cases (empty, null, very large, concurrent, timezones), error handling, async races, off-by-one errors, ignored return values.
3. **Security and data:** missing auth checks on new endpoints, injection, secrets, personal or student data in logs, overly broad CORS or permissions.
4. **Tests:** is the new behaviour tested? Would the tests fail if the code were wrong? Does a bug fix come with a regression test?
5. **Design:** does it follow the patterns and layering rules in AGENTS.md? Does it duplicate an existing utility? Are names accurate? Is there dead code?
6. **Frontend:** keyboard access, accessible names, contrast, and loading, error and empty states.
7. **Performance:** N+1 queries, unbounded fetches or loops, missing pagination. Only raise these where they plausibly matter.
8. **Repo-specific:**
   - No secrets or credentials in firmware or config.
   - Every buffer write in C is bounds-checked, no heap allocation after init.
   - SBOM output is deterministic (sorted, no timestamps except the metadata field), and fixtures are updated.
   - Every VEX `not_affected` verdict carries a justification and evidence.
   - All CRA deadline maths is in UTC with tests at DST boundaries.
   - No code path can submit a report externally.
   - Shift notes contain no number that is not in the source event data.
   - No mention of AI/agents in code, docs or messages.

Skip anything the linter or formatter already enforces.

## 3. Verify before reporting

Confirm every finding by reading the relevant code or running a test. If you can't confirm something, phrase it as a question rather than a bug. Never present speculation as a defect.

## 4. Write findings

Each finding gets:
- a **severity**: `blocking` (a bug, a security problem, a data-loss risk, or new behaviour without a test), `suggestion` (worth doing, not blocking) or `nit` (optional; at most 3 per review)
- a **location**: `path:line`
- **what's wrong and why it matters**, with a concrete scenario
- a **suggested fix** (include code if it's short)

Example:
> **blocking**: `api/services/marking.py:88`
> `grade_submission` divides by `len(rubric.items)`, so a rubric with no items raises `ZeroDivisionError` and the endpoint returns a 500. Return a validation error early, and add a test for an empty rubric.

Summary:
```markdown
## Review summary
<1-2 sentences: overall assessment and whether it's ready to merge>

**Blocking:** <n> · **Suggestions:** <n> · **Nits:** <n>

### What's good
- <specific things done well; leave this out if there's nothing genuine to say>
```

## 5. Post to GitHub

Post everything as **one** review with inline comments, so it arrives as a single notification:

```bash
# /tmp/review.json
{
  "commit_id": "<headRefOid>",
  "event": "COMMENT",
  "body": "<summary markdown>",
  "comments": [
    { "path": "api/services/marking.py", "line": 88, "side": "RIGHT", "body": "**blocking**: ..." }
  ]
}

gh api repos/{owner}/{repo}/pulls/<n>/reviews --method POST --input /tmp/review.json
```

- `line` must be a line that appears in the diff (the RIGHT side). Findings on unchanged lines go in the summary body instead.
- Use `event: "COMMENT"`. GitHub doesn't let a PR's author approve their own PR or request changes on it. When reviewing someone else's PR, only use `APPROVE` or `REQUEST_CHANGES` after the user confirms.

## Rules

- If you find nothing blocking, say so plainly. Don't invent findings to look thorough.
- Report findings; don't push fixes to the PR branch during the review. Fixes happen in phase 5 of `ship-change`.
- Comment on the code, not the author. Be direct and specific.
- No AI/agent attribution in the review text.
