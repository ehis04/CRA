"""Integration tests for the device simulator."""

from __future__ import annotations

import json
from pathlib import Path

import pytest

from shiftnote.sim import (
    DeviceSimulator,
    SimulatorConfig,
    load_recorded_samples,
)
from shiftnote.sim.simulator import SimulatorError


class InMemoryPublisher:
    """Captures published MQTT messages without touching the network."""

    def __init__(self) -> None:
        self.messages: list[tuple[str, str, int]] = []

    def publish(self, topic: str, payload: str, qos: int = 1) -> None:
        self.messages.append((topic, payload, qos))


def test_simulator_publishes_schema_v1_synthetic_heartbeats() -> None:
    cfg = SimulatorConfig(
        device_id="shiftnote-test-01",
        firmware_version="0.1.0",
        build_id="deadbeef1234",
    )
    sim = DeviceSimulator(cfg)
    pub = InMemoryPublisher()

    sent = sim.run_synthetic(pub, count=2, step_ms=10_000)

    assert len(sent) == 2
    assert len(pub.messages) == 2
    topic, raw_payload, qos = pub.messages[0]
    assert topic == "shiftnote/v1/devices/shiftnote-test-01/heartbeat"
    assert qos == 1
    parsed = json.loads(raw_payload)
    assert parsed == {
        "schema_version": 1,
        "type": "heartbeat",
        "device_id": "shiftnote-test-01",
        "firmware_version": "0.1.0",
        "build_id": "deadbeef1234",
        "uptime_ms": 10000,
        "wifi_rssi_dbm": -55,
    }


def test_simulator_publishes_from_recorded_jsonl(tmp_path: Path) -> None:
    fixture = tmp_path / "samples.jsonl"
    fixture.write_text(
        '{"uptime_ms": 5000, "wifi_rssi_dbm": -62}\n'
        '{"uptime_ms": 35000, "wifi_rssi_dbm": -64}\n',
        encoding="utf-8",
    )
    sim = DeviceSimulator(SimulatorConfig(device_id="shiftnote-rec-01"))
    pub = InMemoryPublisher()

    samples = load_recorded_samples(fixture)
    sent = sim.run_recorded(pub, samples)

    assert [item.uptime_ms for item in sent] == [5000, 35000]
    assert [item.wifi_rssi_dbm for item in sent] == [-62, -64]
    assert all(m[0] == "shiftnote/v1/devices/shiftnote-rec-01/heartbeat" for m in pub.messages)


def test_load_recorded_samples_rejects_missing_file(tmp_path: Path) -> None:
    with pytest.raises(SimulatorError):
        load_recorded_samples(tmp_path / "missing.jsonl")
