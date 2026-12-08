#ifndef SHIFTNOTE_LOG_H
#define SHIFTNOTE_LOG_H

#include <stdint.h>

typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO = 1,
    LOG_LEVEL_WARN = 2,
    LOG_LEVEL_ERROR = 3,
} shiftnote_log_level_t;

void shiftnote_log(shiftnote_log_level_t level,
                   const char *component,
                   const char *message,
                   uint32_t uptime_ms);

#endif /* SHIFTNOTE_LOG_H */
