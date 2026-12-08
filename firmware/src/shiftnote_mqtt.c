#include "shiftnote_mqtt.h"
#include "shiftnote_log.h"
#include "shiftnote_msg.h"

#include "lwip/altcp_tls.h"
#include "lwip/apps/mqtt.h"
#include "lwip/dns.h"
#include "lwip/ip_addr.h"
#include "mbedtls/platform_time.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include <string.h>

mbedtls_ms_time_t mbedtls_ms_time(void) {
    return (mbedtls_ms_time_t)to_ms_since_boot(get_absolute_time());
}

static mqtt_client_t *g_mqtt_client = NULL;
static struct altcp_tls_config *g_tls_config = NULL;
static bool g_mqtt_connected = false;
static uint16_t g_broker_port = 8883U;
static char g_device_id[64];

static uint32_t now_ms(void) {
    return to_ms_since_boot(get_absolute_time());
}

static void mqtt_connection_cb(mqtt_client_t *client,
                               void *arg,
                               mqtt_connection_status_t status) {
    (void)client;
    (void)arg;
    if (status == MQTT_CONNECT_ACCEPTED) {
        g_mqtt_connected = true;
        shiftnote_log(LOG_LEVEL_INFO, "mqtt", "connected over tls", now_ms());
    } else {
        g_mqtt_connected = false;
        shiftnote_log(LOG_LEVEL_WARN, "mqtt", "disconnected or rejected", now_ms());
    }
}

static void mqtt_pub_request_cb(void *arg, err_t result) {
    (void)arg;
    if (result != ERR_OK) {
        shiftnote_log(LOG_LEVEL_WARN, "mqtt", "publish failed", now_ms());
    }
}

static void connect_to_ip(const ip_addr_t *ipaddr) {
    struct mqtt_connect_client_info_t ci;
    memset(&ci, 0, sizeof(ci));
    ci.client_id = g_device_id;
    ci.keep_alive = 60;
    ci.tls_config = g_tls_config;

    cyw43_arch_lwip_begin();
    err_t err = mqtt_client_connect(g_mqtt_client, ipaddr, g_broker_port, mqtt_connection_cb, NULL, &ci);
    cyw43_arch_lwip_end();

    if (err != ERR_OK) {
        shiftnote_log(LOG_LEVEL_ERROR, "mqtt", "mqtt_client_connect failed", now_ms());
    }
}

static void dns_found_cb(const char *name, const ip_addr_t *ipaddr, void *arg) {
    (void)name;
    (void)arg;
    if (ipaddr == NULL) {
        shiftnote_log(LOG_LEVEL_ERROR, "mqtt", "dns lookup failed", now_ms());
        return;
    }
    connect_to_ip(ipaddr);
}

int shiftnote_mqtt_start(const char *host,
                         uint16_t port,
                         const char *device_id,
                         const char *ca_pem) {
    if (host == NULL || device_id == NULL) {
        return -1;
    }

    size_t id_len = strlen(device_id);
    if (id_len == 0U || id_len >= sizeof(g_device_id)) {
        return -1;
    }
    memcpy(g_device_id, device_id, id_len + 1U);
    g_broker_port = port;

    if (g_mqtt_client == NULL) {
        g_mqtt_client = mqtt_client_new();
        if (g_mqtt_client == NULL) {
            return -1;
        }
    }

    if (g_tls_config == NULL) {
        if (ca_pem != NULL && ca_pem[0] != '\0') {
            g_tls_config = altcp_tls_create_config_client((const u8_t *)ca_pem, strlen(ca_pem) + 1U);
        } else {
            g_tls_config = altcp_tls_create_config_client(NULL, 0);
        }
        if (g_tls_config == NULL) {
            shiftnote_log(LOG_LEVEL_ERROR, "mqtt", "tls config init failed", now_ms());
            return -1;
        }
    }

    ip_addr_t resolved;
    cyw43_arch_lwip_begin();
    err_t err = dns_gethostbyname(host, &resolved, dns_found_cb, NULL);
    cyw43_arch_lwip_end();

    if (err == ERR_OK) {
        connect_to_ip(&resolved);
    } else if (err != ERR_INPROGRESS) {
        shiftnote_log(LOG_LEVEL_ERROR, "mqtt", "dns_gethostbyname failed", now_ms());
        return -1;
    }

    return 0;
}

bool shiftnote_mqtt_is_connected(void) {
    return g_mqtt_connected;
}

int shiftnote_mqtt_publish_heartbeat(const char *device_id,
                                     const char *fw_version,
                                     const char *build_id,
                                     uint32_t uptime_ms,
                                     int32_t rssi_dbm) {
    if (!g_mqtt_connected || g_mqtt_client == NULL) {
        return -1;
    }

    char topic[128];
    char payload[256];

    if (shiftnote_format_heartbeat_topic(topic, sizeof(topic), device_id) < 0) {
        return -1;
    }
    int payload_len = shiftnote_format_heartbeat_payload(
        payload, sizeof(payload), device_id, fw_version, build_id, uptime_ms, rssi_dbm);
    if (payload_len < 0) {
        return -1;
    }

    cyw43_arch_lwip_begin();
    err_t err = mqtt_publish(
        g_mqtt_client,
        topic,
        payload,
        (u16_t)payload_len,
        1,
        0,
        mqtt_pub_request_cb,
        NULL);
    cyw43_arch_lwip_end();

    return (err == ERR_OK) ? 0 : -1;
}
