#include "logger.h"

#include <stdarg.h>
#include <stdio.h>

// By default, print every log level.
static nes_log_level_t s_log_level = NES_DEBUG;

void nes_log_set_level(nes_log_level_t level)
{
    s_log_level = level;
}

nes_log_level_t nes_log_get_level(void)
{
    return s_log_level;
}

// Human-readable name for a log level.
static const char* s_level_name(nes_log_level_t level)
{
    switch (level)
    {
    case NES_NONE:
        return "NONE";
    case NES_ERROR:
        return "ERROR";
    case NES_WARN:
        return "WARN";
    case NES_INFO:
        return "INFO";
    case NES_DEBUG:
        return "DEBUG";
    default:
        return "UNKNOWN";
    }
}

// Strip any directory components from a file path so only the filename is printed.
static const char* s_basename(const char* path)
{
    const char* base = path;

    for (const char* p = path; *p != '\0'; p++)
    {
        if ((*p == '/') || (*p == '\\'))
        {
            base = p + 1;
        }
    }

    return base;
}

void nes_log(nes_log_level_t level, const char* file, int line, const char* format, ...)
{
    if ((level <= NES_NONE) || (level > s_log_level))
    {
        return;
    }

    // Pad the level tag and location to fixed widths so every message starts
    // in the same column. A location longer than 32 characters pushes the
    // message right rather than being truncated.
    char level_tag[16];
    char location[64];
    snprintf(level_tag, sizeof(level_tag), "[%s]", s_level_name(level));
    snprintf(location, sizeof(location), "%s:%d", s_basename(file), line);
    fprintf(stderr, "%-7s %-32s ", level_tag, location);

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fputc('\n', stderr);
}
