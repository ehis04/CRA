"""Device simulator publishing schema-v1 MQTT heartbeats from synthetic or recorded data."""

from __future__ import annotations

import json
import time
from collections.abc import Iterable
from dataclasses import dataclass
from pathlib import Path
from typing import Literal, Protocol

import paho.mqtt.client as mqtt
from paho.mqtt.enums import CallbackAPIVersion
from pydantic import BaseModel, Field

from shiftnote.errors import ShiftnoteError


class SimulatorError(ShiftnoteError):
    """Raised when the device simulator encounters invalid input or broker failure."""


class HeartbeatPayload(BaseModel):
    """Schema-v1 heartbeat payload matching docs/messages.md."""

    schema_version: Literal[1] = 1
    type: Literal["heartbeat"] = "heartbeat"
    device_id: str = Field(min_length=1)
    firmware_version: str = Field(min_length=1)
    build_id: str = Field(min_length=1)
    uptime_ms: int = Field(ge=0)
    wifi_rssi_dbm: int


class MqttPublisher(Protocol):
    """Minimal publisher interface for decoupling MQTT transport in tests."""

    def publish(self, topic: str, payload: str, qos: int = 1) -> None: ...


@dataclass(frozen=True)
class SimulatorConfig:
    """Configuration for a simulated Shiftnote device."""

    device_id: str = "shiftnote-sim-001"
    firmware_version: str = "0.1.0"
    build_id: str = "sim000000000"
    host: str = "localhost"
    port: int = 8883
    ca_cert: Path | None = None
    interval_s: float = 0.0


class PahoMqttPublisher:
    """MQTT over TLS publisher backed by paho-mqtt."""

    def __init__(self, host: str, port: int, client_id: str, ca_cert: Path | None = None) -> None:
        self._client = mqtt.Client(CallbackAPIVersion.VERSION2, client_id=client_id)
        if ca_cert is not None:
            self._client.tls_set(ca_certs=str(ca_cert))
        self._host = host
        self._port = port

    def __enter__(self) -> PahoMqttPublisher:
        self._client.connect(self._host, self._port, keepalive=60)
        self._client.loop_start()
        return self

    def __exit__(self, exc_type: object, exc: object, tb: object) -> None:
        self._client.loop_stop()
        self._client.disconnect()

    def publish(self, topic: str, payload: str, qos: int = 1) -> None:
        info = self._client.publish(topic, payload, qos=qos)
        info.wait_for_publish(timeout=5.0)


def load_recorded_samples(path: Path) -> list[tuple[int, int]]:
    """Loads (uptime_ms, wifi_rssi_dbm) pairs from a JSONL fixture file."""
    if not path.exists():
        raise SimulatorError(f"Recorded data file not found: {path}")

    samples: list[tuple[int, int]] = []
    for line_no, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), start=1):
        stripped = raw.strip()
        if not stripped:
            continue
        try:
            obj = json.loads(stripped)
            uptime_ms = int(obj["uptime_ms"])
            rssi_dbm = int(obj.get("wifi_rssi_dbm", -55))
        except (KeyError, TypeError, ValueError, json.JSONDecodeError) as exc:
            raise SimulatorError(f"Invalid sample at {path}:{line_no}") from exc
        samples.append((uptime_ms, rssi_dbm))
    return samples


class DeviceSimulator:
    """Publishes schema-v1 heartbeats for a simulated device."""

    def __init__(self, config: SimulatorConfig) -> None:
        self._config = config

    def topic(self) -> str:
        return f"shiftnote/v1/devices/{self._config.device_id}/heartbeat"

    def build_heartbeat(self, uptime_ms: int, rssi_dbm: int = -55) -> HeartbeatPayload:
        return HeartbeatPayload(
            device_id=self._config.device_id,
            firmware_version=self._config.firmware_version,
            build_id=self._config.build_id,
            uptime_ms=uptime_ms,
            wifi_rssi_dbm=rssi_dbm,
        )

    def publish_once(
        self,
        publisher: MqttPublisher,
        uptime_ms: int,
        rssi_dbm: int = -55,
    ) -> HeartbeatPayload:
        payload = self.build_heartbeat(uptime_ms=uptime_ms, rssi_dbm=rssi_dbm)
        publisher.publish(self.topic(), payload.model_dump_json(), qos=1)
        return payload

    def run_synthetic(
        self,
        publisher: MqttPublisher,
        count: int,
        step_ms: int = 30_000,
    ) -> list[HeartbeatPayload]:
        if count < 0:
            raise SimulatorError("count must be non-negative")
        sent: list[HeartbeatPayload] = []
        for idx in range(count):
            uptime_ms = (idx + 1) * step_ms
            rssi = -55 - (idx % 5)
            sent.append(self.publish_once(publisher, uptime_ms=uptime_ms, rssi_dbm=rssi))
            if self._config.interval_s > 0 and idx + 1 < count:
                time.sleep(self._config.interval_s)
        return sent

    def run_recorded(
        self,
        publisher: MqttPublisher,
        samples: Iterable[tuple[int, int]],
    ) -> list[HeartbeatPayload]:
        sent: list[HeartbeatPayload] = []
        for idx, (uptime_ms, rssi_dbm) in enumerate(samples):
            if idx > 0 and self._config.interval_s > 0:
                time.sleep(self._config.interval_s)
            sent.append(self.publish_once(publisher, uptime_ms=uptime_ms, rssi_dbm=rssi_dbm))
        return sent
