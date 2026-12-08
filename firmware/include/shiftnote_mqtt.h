#ifndef SHIFTNOTE_MQTT_H
#define SHIFTNOTE_MQTT_H

#include <stdbool.h>
#include <stdint.h>

/* Initializes the lwIP MQTT over TLS client and starts connecting to the broker. */
int shiftnote_mqtt_start(const char *host,
                         uint16_t port,
                         const char *device_id,
                         const char *ca_pem);

/* Returns true when the MQTT client is connected to the broker. */
bool shiftnote_mqtt_is_connected(void);

/* Publishes a heartbeat message (schema v1). Returns 0 on success, -1 on error. */
int shiftnote_mqtt_publish_heartbeat(const char *device_id,
                                     const char *fw_version,
                                     const char *build_id,
                                     uint32_t uptime_ms,
                                     int32_t rssi_dbm);

#endif /* SHIFTNOTE_MQTT_H */
