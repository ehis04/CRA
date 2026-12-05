# 08 — Human-required steps

These are the **only** points where the project owner takes part. Everything else is done by the developer autonomously. For each step: open an issue from `.github/ISSUE_TEMPLATE/human_step.md`, label it `human-required` and the milestone, list exactly what the owner must do (with links and copy-paste commands), what it unblocks, and what work continues meanwhile. Keep `docs/human-steps.md` up to date. Never wait idle: move to the next unblocked ticket.

| ID | Step | When | Blocks | What the owner does | Developer prepares |
|---|---|---|---|---|---|
| HUMAN-01 | Confirm kit choices | Start | M0-01 (soft) | Confirm Option A (commit the instruction files), Apache-2.0 licence, past-tense commits; optionally update their global `AGENTS.md` to past tense | A short summary of the choices with the recommendation; proceeds with the recommendation if no answer, and records that |
| HUMAN-02 | Create the GitHub repo and give access | Start | M0 | Create `shiftnote` (private to start) under `ehis04`; push the first commit with `git push --no-verify -u origin main` per kit SETUP §2; grant the development environment push access; apply SETUP §7 settings if the token can't | Exact commands; initial commit contents |
| HUMAN-03 | Confirm the project name | Before M10 | M10-02 (soft) | Choose "Shiftnote" or another name; check trademark/domain/GitHub conflicts | 3 alternatives with quick conflict-search notes |
| HUMAN-04 | Buy hardware | Before M7 | M7 | Already bought or planned: 2× Pico 2 W (headers), BME280, Debug Probe, data cable, breadboard kit. **Add:** a 3-axis accelerometer/IMU breakout with headers or STEMMA QT (e.g. LSM6DSOX, ADXL345 or MPU-6050 class), a small USB fan, and a STEMMA QT-to-jumper cable if needed | Exact part list with links and prices at M7-01 |
| HUMAN-05 | Flash and wire the board | M7, M9 | M7-02 onward, M9-03 | Wire per diagram; hold BOOTSEL and copy the UF2 from the CI artefact; report serial output | Wiring diagram, photo-friendly pin table, one-command flash/serial instructions for Windows |
| HUMAN-06 | Local network and broker | M7 | M7-06 | Put Wi-Fi details in `firmware/config/secrets.h` (never committed); run `docker compose up` for Mosquitto on their machine; allow the port on the firewall | Template header, compose file, certificate script, troubleshooting list |
| HUMAN-07 | Record machine data | M7 | M7-04/05 | Follow the recording protocol: normal and induced-fault sessions with the USB fan; label sessions | Protocol, recorder command, checklist per session |
| HUMAN-08 | NVD API key (optional) | M3 | Faster feed refresh only | Request a free NVD API key; add as repo secret `NVD_API_KEY` | Instructions; works without it, just slower |
| HUMAN-09 | Language-model key and spend cap (optional) | M8 | M8-03 model writer only | Create a key, set a monthly cap, add as secret | Interface and template fallback already working |
| HUMAN-10 | Signing key custody | M9 | M9-01 signed releases | Generate the Ed25519 key on their own machine with the provided script, keep the private key offline/backed up, add it as secret `SIGNING_KEY` | Script, instructions, what happens if lost |
| HUMAN-11 | Legal wording review | M10 | Publishing | Read README disclaimers and the CRA sections; optionally ask someone with CRA expertise | Disclaimer text; list of every regulatory claim with its source |
| HUMAN-12 | Audit the triage gold set | M4 (before publishing results) | Publishing M4 results | Review a random sample (~20) of gold-set verdicts with the provided reasoning; mark agree/disagree | Sample, one-page guide, form |
| HUMAN-13 | Responsible disclosure (only if needed) | Any time | That finding | If a new, undisclosed vulnerability is found upstream, the owner handles private disclosure to the maintainer | Private write-up kept out of the public repo |
| HUMAN-14 | Go public | M10 | M10-04 | Decide to make the repo public, publish the fixture dataset, and post the write-up | Release checklist, secrets scan result, draft post text |
| HUMAN-15 | Record the demo | M10 | M10-03 | Record the 3–4 minute demo with the hardware following the script | Script, shot list, simulator dry run |

## Never a human step (the developer never does these, and they are not delegated either)

- Submitting anything to ENISA's Single Reporting Platform or a CSIRT. Out of scope entirely.
- Programming OTP fuses or enabling secure boot. Out of scope unless the owner chooses to do it personally on a spare board, outside this plan.
- Wiring to mains power.
