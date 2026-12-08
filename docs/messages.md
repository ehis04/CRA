# Message Schemas

All device-to-platform messages are UTF-8 JSON over MQTT (QoS 1, TLS 1.2+).

## Topics

| Message | Topic | Direction |
|---|---|---|
| Heartbeat | `shiftnote/v1/devices/<device_id>/heartbeat` | Device -> Platform |
| Anomaly event | `shiftnote/v1/devices/<device_id>/event` | Device -> Platform |

## Heartbeat (Schema v1)

Published periodically (default: every 30 s) so the platform knows which firmware version and build id are deployed across the fleet.

```json
{
  "schema_version": 1,
  "type": "heartbeat",
  "device_id": "shiftnote-001",
  "firmware_version": "0.1.0",
  "build_id": "abc123def456",
  "uptime_ms": 30000,
  "wifi_rssi_dbm": -55
}
```

| Field | Type | Required | Notes |
|---|---|---|---|
| `schema_version` | integer | yes | Must be `1` |
| `type` | string | yes | `"heartbeat"` |
| `device_id` | string | yes | Unique device identifier |
| `firmware_version` | string | yes | Semantic version compiled into firmware |
| `build_id` | string | yes | Short git SHA or `"unknown"` |
| `uptime_ms` | integer | yes | Milliseconds since boot (`>= 0`) |
| `wifi_rssi_dbm` | integer | yes | Wi-Fi RSSI in dBm (`0` if unavailable) |
