# Shiftnote: CRA-ready connected device — project plan pack

**Working title:** Shiftnote (to be confirmed, see HUMAN-03).
**One line:** a clip-on machine-health sensor for small manufacturers that writes plain-English shift-handover notes, built and run the way a small EU manufacturer must now run a connected product under the Cyber Resilience Act (CRA): build-time firmware SBOMs, vulnerability monitoring, build-aware triage, 24h/72h/14-day reporting clocks and a signed update path.

This pack is the complete brief for building the project. It is written for the developer who will carry out the work end to end.

## How this project is run

This project runs as an **autonomous workflow**. The developer working from this pack has full control of design, implementation, testing, merging and documentation, from the first commit to the finished portfolio piece. The project owner steps in **only** at the steps listed in `08-human-steps.md` (hardware, accounts, credentials, keys, money, legal wording, publishing). Every one of those steps is tagged `HUMAN-nn` wherever it appears in this pack.

Rules that follow from this:

- Do not wait for approval on anything that is not a `HUMAN-nn` step. Decide, record the decision in `docs/decisions.md`, and keep going.
- When a ticket is blocked on a `HUMAN-nn` step, open the hand-off issue (template in `09-autonomous-workflow.md`), then move to the next unblocked ticket. Stop completely only when nothing unblocked is left.
- Keep `STATUS.md` in the repo current so the owner can see progress at a glance.

## Built on the repo agent kit

The repository is set up from the owner's **repo agent kit** (`repo-agent-kit/`: `SETUP.md`, `repo/`, `nested-examples/`, `global/`). Before doing anything else, read every file in the kit, then apply the adaptations in `02-kit-adaptation.md`. Drafts of the adapted files are in `starter-files/`; treat them as a starting point, check them against the kit, and fix anything that has drifted.

## Reading order

| File | What it covers |
|---|---|
| `00-README.md` | This file: how to use the pack |
| `01-project-brief.md` | What is being built, why now, who it is for, scope and non-goals |
| `02-kit-adaptation.md` | Exactly which parts of the agent repo kit to adapt, and how |
| `03-architecture.md` | System design, repo layout, components, data flows, tech stack |
| `04-data-and-licensing.md` | Every data source and dependency, its licence and how it is used |
| `05-roadmap.md` | Milestones M0–M10, their order, exit criteria and dependencies |
| `06-backlog.md` | Ticket-level backlog (M0-01 …) with acceptance criteria |
| `07-evaluation.md` | What is measured, how, and the honesty rules for results |
| `08-human-steps.md` | Every HUMAN-nn step, what it unblocks and how to hand it off |
| `09-autonomous-workflow.md` | Operating loop, git conventions, definition of done, stop rules |
| `10-risks.md` | Risks, mitigations and hard safety rules |
| `11-portfolio-outputs.md` | The finished artefacts: README, write-up, demo, CV lines |
| `starter-files/` | Draft adapted kit files: AGENTS.md, nested guides, `.claude/settings.json`, `.github/` templates, STATUS.md, decisions.md, design system, and `SKILL-EDITS.md` (edits to the five kit skills) |

## Hard rules (repeated in full in `09` and `10`)

1. Never submit anything to the real ENISA Single Reporting Platform or any authority. Reports are drafts only.
2. Never program OTP fuses or enable secure boot on any board (no `picotool otp` writes). Signing is done and verified in software only, unless the owner does it personally (HUMAN-11).
3. Never commit secrets, Wi-Fi credentials, API keys or signing keys.
4. Never wire anything to mains power. The "machine" in this project is a USB fan or similar low-voltage device.
5. If a genuinely new, undisclosed vulnerability is found in any upstream component, stop work on it and hand it to the owner for private disclosure (HUMAN-13). Do not publish details.
6. Conventional commits with a **past-tense** summary (`feat: implemented cmake file api reader`), type-based branch names (`feat/sbom-generator`), and no mention of AI, assistants or agents in commits, PRs, issues, code, comments or project docs.
