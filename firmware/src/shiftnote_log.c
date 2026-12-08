#include "shiftnote_log.h"
#include "shiftnote_version.h"

#include <stdio.h>

static const char *level_str(shiftnote_log_level_t level) {
    switch (level) {
        case LOG_LEVEL_DEBUG:
            return "DEBUG";
        case LOG_LEVEL_INFO:
            return "INFO";
        case LOG_LEVEL_WARN:
            return "WARN";
        case LOG_LEVEL_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

void shiftnote_log(shiftnote_log_level_t level,
                   const char *component,
                   const char *message,
                   uint32_t uptime_ms) {
    char buf[256];
    const char *comp = (component != NULL) ? component : "core";
    const char *msg = (message != NULL) ? message : "";

    int n = snprintf(
        buf,
        sizeof(buf),
        "{\"ts_ms\":%lu,\"level\":\"%s\",\"component\":\"%s\",\"version\":\"%s\",\"build\":\"%s\",\"msg\":\"%s\"}\n",
        (unsigned long)uptime_ms,
        level_str(level),
        comp,
        SHIFTNOTE_VERSION,
        SHIFTNOTE_BUILD_ID,
        msg);

    if (n > 0) {
        fputs(buf, stdout);
    }
}
