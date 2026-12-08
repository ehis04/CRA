#ifndef SHIFTNOTE_MSG_H
#define SHIFTNOTE_MSG_H

#include <stddef.h>
#include <stdint.h>

/* Formats the MQTT heartbeat topic into buf. Returns bytes written or -1 on error/truncation. */
int shiftnote_format_heartbeat_topic(char *buf, size_t buf_len, const char *device_id);

/* Formats the schema-v1 heartbeat JSON payload into buf. Returns bytes written or -1 on error/truncation. */
int shiftnote_format_heartbeat_payload(char *buf,
                                       size_t buf_len,
                                       const char *device_id,
                                       const char *fw_version,
                                       const char *build_id,
                                       uint32_t uptime_ms,
                                       int32_t rssi_dbm);

#endif /* SHIFTNOTE_MSG_H */
