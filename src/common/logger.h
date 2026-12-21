#ifndef NES_LOGGER_H
#define NES_LOGGER_H

// Simple logger for the emulator.
//
// Logging is important for tracing emulator behavior, but we need a way to control
// and suppress them for mission-mode runs, as logging will inflate cycle times otherwise.

#include <stdarg.h>
#include <stdio.h>

typedef enum
{
    NES_NONE = 0, // Suppress all log output
    NES_ERROR,
    NES_WARN,
    NES_INFO,
    NES_DEBUG,
} nes_log_level_t;

#if defined(__GNUC__) || defined(__clang__)
#define NES_LOG_PRINTF_FORMAT(fmt_idx, arg_idx) __attribute__((format(printf, fmt_idx, arg_idx)))
#else
#define NES_LOG_PRINTF_FORMAT(fmt_idx, arg_idx)
#endif

// Set the minimum level that will be printed. Messages below this level are dropped.
void nes_log_set_level(nes_log_level_t level);

// Get the current minimum log level.
nes_log_level_t nes_log_get_level(void);

// Internal logging implementation. Use the NES_LOG macro instead of calling this directly.
void nes_log(nes_log_level_t level, const char* file, int line, const char* format, ...)
    NES_LOG_PRINTF_FORMAT(4, 5);

#define NES_LOG(level, ...) \
    nes_log((level), __FILE__, __LINE__, __VA_ARGS__)

#endif
