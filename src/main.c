#include <ctype.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "bus.h"
#include "cpu.h"
#include "memory.h"
#include "status.h"
#include "cartridge.h"
#include "logger.h"

status_t initialize_hardware()
{
    status_t status = STATUS_SUCCESS;

    status = memory_init();
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "memory_init failed with error %d", status);
        return status;
    }

    status = cpu_init();
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "cpu_init failed with error %d", status);
        return status;
    }

    return status;
}

static bool parse_verbosity(const char* text, int* out_verbosity)
{
    if ((text == NULL) || (*text == '\0'))
    {
        return false;
    }

    int value = 0;
    for (const char* p = text; *p != '\0'; p++)
    {
        if (!isdigit((unsigned char)*p))
        {
            return false;
        }
        value = value * 10 + (*p - '0');
        if (value > 4)
        {
            return false;
        }
    }

    *out_verbosity = value;
    return true;
}

// Verbosity: 0 = no logs, 1 = error, 2 = warn, 3 = info, 4 = debug.
static nes_log_level_t verbosity_to_log_level(int verbosity)
{
    switch (verbosity)
    {
    case 0:
        return NES_NONE;
    case 1:
        return NES_ERROR;
    case 2:
        return NES_WARN;
    case 3:
        return NES_INFO;
    case 4:
        return NES_DEBUG;
    default:
        return NES_NONE;
    }
}

static void print_usage(const char* program)
{
    fprintf(stderr, "Usage: %s [-v <0-4>] <rom_file.nes>\n", program);
    fprintf(stderr, "  -v <0-4>  Verbosity: 0 = no logs, 1 = error, 2 = warn, 3 = info, 4 = debug (default 4)\n");
}

int main(int argc, char *argv[])
{
    status_t status = STATUS_SUCCESS;
    const char* rom_file_path = NULL;
    int verbosity = 4;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-v") == 0)
        {
            if ((i + 1 >= argc) || !parse_verbosity(argv[i + 1], &verbosity))
            {
                print_usage(argv[0]);
                return -1;
            }
            i++;
        }
        else if (rom_file_path == NULL)
        {
            rom_file_path = argv[i];
        }
        else
        {
            print_usage(argv[0]);
            return -1;
        }
    }

    if (rom_file_path == NULL)
    {
        print_usage(argv[0]);
        return -1;
    }

    nes_log_set_level(verbosity_to_log_level(verbosity));

    status = bus_init();
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "bus_init failed with error %d", status);
        return -1;
    }

    status = cartridge_init(rom_file_path);
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "Failed with error %d", status);
        return -1;
    }

    status = initialize_hardware();
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "Hardware initialization failed with error %d", status);
        return -1;
    }

    while (true)
    {
        int status = bus_execute_clock_cycle();

        if (status != 0)
        {
            NES_LOG(NES_ERROR, "Failed to execute CPU cycle");
            break;
        }
    }
}