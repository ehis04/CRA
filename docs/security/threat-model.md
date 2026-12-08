# Shiftnote Threat Model

## 1. Scope and System Overview

Shiftnote consists of two parts:

1. **Device (Raspberry Pi Pico 2 W, RP2350):** samples low-voltage vibration/ambient sensors, runs on-device feature extraction and anomaly scoring, and publishes JSON messages over MQTT/TLS 1.2+ to a local Mosquitto broker.
2. **Platform (Python 3.12):** ingests telemetry into SQLite, generates shift notes, produces build-time firmware SBOMs, monitors vulnerability feeds (OSV, NVD, EUVD, KEV), performs build-aware VEX triage, and drafts local CRA reports.

This project simulates a small manufacturer's security and reporting process. It does not connect to ENISA's Single Reporting Platform, does not program RP2350 OTP/secure-boot fuses, and does not interface with mains power.

## 2. Assets

| Asset | Location | Impact if Compromised |
|---|---|---|
| Wi-Fi & MQTT credentials | `firmware/config/secrets.h` (gitignored) | Unauthorized network or broker access |
| Local TLS CA & broker keys | `keys/` (gitignored) | Traffic interception or broker impersonation |
| Firmware Ed25519 signing key | Owner-held offline / CI secret (`SIGNING_KEY`) | Arbitrary firmware execution via forged update |
| Telemetry & fleet version data | MQTT messages -> SQLite | Spoofed machine-health events or wrong fleet inventory |
| CRA report drafts & audit log | SQLite + exported JSON/Markdown | Tampered compliance timeline or forged incident history |

## 3. Trust Boundaries

1. **Device <-> Local Broker:** Untrusted local Wi-Fi network; protected by TLS 1.2+ (`pico_lwip_mbedtls`) with local CA pinning (`keys/ca_cert.h`).
2. **Platform <-> Public Vulnerability Feeds:** Outbound HTTPS to OSV, NVD, EUVD, and CISA KEV via a single rate-limited, cached client (`feeds.cache.Client`). Tests run offline against recorded fixtures.
3. **CRA Reporting Module (`cra/`):** Strictly local; no outbound network code path exists (enforced by tests).
4. **Build & Release Pipeline:** Produces deterministic SBOMs, VEX, and signed manifests (`manifest.json`) in CI.

## 4. Threats and Controls

| Threat | Category | Control |
|---|---|---|
| Credential or key leakage in git or firmware repo | Information Disclosure | `secrets.h`, `keys/`, `*.pem`, `*.key`, `.env` are gitignored; `secrets.example.h` and `ca_cert.example.h` contain placeholders only |
| Eavesdropping or tampering on MQTT telemetry | Tampering / Info Disclosure | MQTT over TLS 1.2+ (`port 8883`) using `altcp_tls_mbedtls` and local CA verification; DTLS disabled |
| Malicious or tampered firmware update | Elevation of Privilege | Ed25519 signature verification on release manifest before image swap (M9); software verification only (no OTP fuse writes) |
| Silent tampering with CRA reporting history | Repudiation / Tampering | Append-only hash-chained audit log (`SHA-256` of previous entry) with `shiftnote cra audit verify` (M5) |
| Accidental external submission of draft CRA reports | Integrity / Compliance | `cra/` module has zero outbound HTTP client imports; "export" writes local files only; enforced by network-blocked test |
| Buffer overflow or heap exhaustion in C firmware | Tampering / DoS | Static buffers with explicit bounds checks (`snprintf`), zero `malloc` after init, watchdog enabled |
| Hallucinated numbers in shift-handover notes | Integrity | Facts-only JSON input + deterministic number checker that rejects ungrounded numbers and falls back to template writer (M8) |
