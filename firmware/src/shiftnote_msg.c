#include "shiftnote_msg.h"

#include <stdio.h>

int shiftnote_format_heartbeat_topic(char *buf, size_t buf_len, const char *device_id) {
    if (buf == NULL || buf_len == 0U || device_id == NULL || device_id[0] == '\0') {
        return -1;
    }

    int n = snprintf(buf, buf_len, "shiftnote/v1/devices/%s/heartbeat", device_id);
    if (n < 0 || (size_t)n >= buf_len) {
        return -1;
    }
    return n;
}

int shiftnote_format_heartbeat_payload(char *buf,
                                       size_t buf_len,
                                       const char *device_id,
                                       const char *fw_version,
                                       const char *build_id,
                                       uint32_t uptime_ms,
                                       int32_t rssi_dbm) {
    if (buf == NULL || buf_len == 0U || device_id == NULL || fw_version == NULL ||
        build_id == NULL) {
        return -1;
    }

    int n = snprintf(
        buf,
        buf_len,
        "{\"schema_version\":1,\"type\":\"heartbeat\",\"device_id\":\"%s\","
        "\"firmware_version\":\"%s\",\"build_id\":\"%s\",\"uptime_ms\":%lu,"
        "\"wifi_rssi_dbm\":%ld}",
        device_id,
        fw_version,
        build_id,
        (unsigned long)uptime_ms,
        (long)rssi_dbm);

    if (n < 0 || (size_t)n >= buf_len) {
        return -1;
    }
    return n;
}
