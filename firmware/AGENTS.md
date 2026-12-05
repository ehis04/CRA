# Firmware (firmware/)

Applies to everything under `firmware/`. The root AGENTS.md still applies; this file adds firmware specifics.

## Commands (run from repo root)

| Task | Command |
|---|---|
| Build UF2 | `make firmware` (board `pico2_w`) |
| Host tests | `make test-firmware` (CTest + Unity, `firmware/build-host`) |
| Regenerate SBOM/VEX | `make sbom`, then commit changes in `firmware/sbom/expected/` |
| Serial log | `make monitor` (owner's machine only) |

## Conventions

- Pure logic (features, model, message encoding, manifest parsing) lives in modules with no SDK includes, so it builds and is tested on the host.
- No `malloc` after init. Static buffers with explicit sizes; check every length.
- Config headers in `config/` (`mbedtls_config.h`, `lwipopts.h`, `tusb_config.h`, `btstack_config.h`) are part of the security story: any change needs `make sbom` and a note in the PR on triage impact.
- Secrets only in `config/secrets.h` (gitignored). Keep `config/secrets.example.h` in sync.
- Message formats are versioned and documented in `docs/messages.md`.

## Never

- Edit `extern/pico-sdk` or its submodules. Change the pinned tag instead, with a decision entry.
- Call or document `picotool otp …`, secure-boot enablement or anything that writes OTP.
- Add mains-power wiring to any diagram.
