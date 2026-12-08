"""CLI entry point for the Shiftnote device simulator."""

from __future__ import annotations

import argparse
from pathlib import Path

from shiftnote.sim.simulator import (
    DeviceSimulator,
    PahoMqttPublisher,
    SimulatorConfig,
    load_recorded_samples,
)


class StdoutPublisher:
    """Prints MQTT messages to stdout for --dry-run mode."""

    def publish(self, topic: str, payload: str, qos: int = 1) -> None:
        print(f"[qos={qos}] {topic} {payload}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Simulate a Shiftnote sensor device")
    parser.add_argument("--device-id", default="shiftnote-sim-001")
    parser.add_argument("--firmware-version", default="0.1.0")
    parser.add_argument("--build-id", default="sim000000000")
    parser.add_argument("--host", default="localhost")
    parser.add_argument("--port", type=int, default=8883)
    parser.add_argument("--ca-cert", type=Path, default=None)
    parser.add_argument("--count", type=int, default=3)
    parser.add_argument("--interval", type=float, default=0.0)
    parser.add_argument("--recorded", type=Path, default=None)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)

    cfg = SimulatorConfig(
        device_id=args.device_id,
        firmware_version=args.firmware_version,
        build_id=args.build_id,
        host=args.host,
        port=args.port,
        ca_cert=args.ca_cert,
        interval_s=args.interval,
    )
    sim = DeviceSimulator(cfg)

    if args.dry_run:
        pub = StdoutPublisher()
        if args.recorded is not None:
            sim.run_recorded(pub, load_recorded_samples(args.recorded))
        else:
            sim.run_synthetic(pub, count=args.count)
        return 0

    with PahoMqttPublisher(
        host=cfg.host, port=cfg.port, client_id=cfg.device_id, ca_cert=cfg.ca_cert
    ) as pub_tls:
        if args.recorded is not None:
            sim.run_recorded(pub_tls, load_recorded_samples(args.recorded))
        else:
            sim.run_synthetic(pub_tls, count=args.count)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
