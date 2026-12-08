#include "hardware/watchdog.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include "shiftnote_log.h"
#include "shiftnote_mqtt.h"
#include "shiftnote_version.h"

#if defined(__has_include)
#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.example.h"
#endif
#if __has_include("ca_cert.h")
#include "ca_cert.h"
#else
#include "ca_cert.example.h"
#endif
#else
#include "secrets.example.h"
#include "ca_cert.example.h"
#endif

#define WATCHDOG_TIMEOUT_MS 8000U
#define WIFI_CONNECT_TIMEOUT_MS 15000U
#define LOOP_INTERVAL_MS 1000U
#define HEARTBEAT_INTERVAL_TICKS 30U

static uint32_t uptime_ms(void) {
    return to_ms_since_boot(get_absolute_time());
}

int main(void) {
    stdio_init_all();

    if (watchdog_caused_reboot()) {
        shiftnote_log(LOG_LEVEL_WARN, "watchdog", "rebooted by watchdog", uptime_ms());
    } else {
        shiftnote_log(LOG_LEVEL_INFO, "boot", "clean boot", uptime_ms());
    }

    watchdog_enable(WATCHDOG_TIMEOUT_MS, 1);

    if (cyw43_arch_init() != 0) {
        shiftnote_log(LOG_LEVEL_ERROR, "wifi", "cyw43 init failed", uptime_ms());
        return 1;
    }

    cyw43_arch_enable_sta_mode();
    shiftnote_log(LOG_LEVEL_INFO, "wifi", "connecting to sta", uptime_ms());

    int rc = cyw43_arch_wifi_connect_timeout_ms(
        SHIFTNOTE_WIFI_SSID,
        SHIFTNOTE_WIFI_PASSWORD,
        CYW43_AUTH_WPA2_AES_PSK,
        WIFI_CONNECT_TIMEOUT_MS);
    if (rc != 0) {
        shiftnote_log(LOG_LEVEL_WARN, "wifi", "initial connect failed; retrying in loop", uptime_ms());
    } else {
        shiftnote_log(LOG_LEVEL_INFO, "wifi", "connected", uptime_ms());
        shiftnote_mqtt_start(
            SHIFTNOTE_MQTT_HOST,
            SHIFTNOTE_MQTT_PORT,
            SHIFTNOTE_DEVICE_ID,
            SHIFTNOTE_CA_CERT_PEM);
    }

    uint32_t tick = 0U;
    while (true) {
        watchdog_update();
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, (tick % 2U) == 0U ? 1 : 0);
        if ((tick % HEARTBEAT_INTERVAL_TICKS) == 0U) {
            if (shiftnote_mqtt_is_connected()) {
                int32_t rssi = 0;
                (void)cyw43_wifi_get_rssi(&cyw43_state, &rssi);
                shiftnote_mqtt_publish_heartbeat(
                    SHIFTNOTE_DEVICE_ID,
                    SHIFTNOTE_VERSION,
                    SHIFTNOTE_BUILD_ID,
                    uptime_ms(),
                    rssi);
            }
            shiftnote_log(LOG_LEVEL_INFO, "main", "alive", uptime_ms());
        }
        tick++;
        sleep_ms(LOOP_INTERVAL_MS);
    }
}
