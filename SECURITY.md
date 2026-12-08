# Security Policy

## Scope

This repository implements **Shiftnote**, a reference machine-health sensor and Cyber Resilience Act (CRA) compliance-pipeline simulation for a Raspberry Pi Pico 2 W device and its local Python platform.

- This project is a simulation of a manufacturer's process and does not constitute legal advice or formal CRA compliance certification.
- Out of scope: real submissions to ENISA or any CSIRT, RP2350 OTP/secure-boot fuse programming, and mains-powered hardware.

## Supported Versions

| Version | Supported |
|---|---|
| `Development` (pre-release) | Active development |
| `0.1.x` | Current milestone baseline |

## Reporting a Vulnerability

Please **do not** open a public GitHub issue for security vulnerabilities, leaked credentials, or newly discovered flaws in upstream dependencies.

1. Use GitHub's **Private Vulnerability Reporting** (Security -> Advisories -> Report a vulnerability) on this repository if enabled, or contact the repository maintainer directly.
2. Include:
   - Affected component (`firmware/` or `platform/`), version/commit SHA, and configuration.
   - Steps to reproduce or proof-of-concept.
   - Potential impact and any suggested remediation.

## Response Targets

- **Acknowledgement:** within **48 hours** of receipt.
- **Initial assessment:** within **7 days**, including severity and affected-build status.
- **Fix & disclosure:** coordinated with the reporter; security fixes are accompanied by updated SBOM/VEX records and a release advisory.
