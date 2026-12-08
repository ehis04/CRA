#include "hardware/watchdog.h"
#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"

#include "shiftnote_log.h"

#if defined(__has_include)
#if __has_include("secrets.h")
#include "secrets.h"
#else
#include "secrets.example.h"
#endif
#else
#include "secrets.example.h"
#endif

#define WATCHDOG_TIMEOUT_MS 8000U
#define WIFI_CONNECT_TIMEOUT_MS 15000U
#define LOOP_INTERVAL_MS 1000U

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
    }

    uint32_t tick = 0U;
    while (true) {
        watchdog_update();
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, (tick % 2U) == 0U ? 1 : 0);
        if ((tick % 10U) == 0U) {
            shiftnote_log(LOG_LEVEL_INFO, "main", "alive", uptime_ms());
        }
        tick++;
        sleep_ms(LOOP_INTERVAL_MS);
    }
}
