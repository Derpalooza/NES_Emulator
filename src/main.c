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
#include "nes_memory_map.h"

static cpu_t        cpu         = {0};
static memory_t     memory      = {0};
static cartridge_t  cartridge   = {0};

static const bus_device_t g_bus_devices[NUM_BUS_DEVICES] = {
    [BUS_DEVICE_CPU] = {
        .events = {
            .on_clock_cycle = cpu_execute_cycle,
            .on_read = NULL,
            .on_write = NULL,
        },
        .context = &cpu,
        .address = 0x0,
        .size = 0x0,
    },
    [BUS_DEVICE_RAM] = {
        .events = {
            .on_clock_cycle = NULL,
            .on_read = memory_read,
            .on_write = memory_write
        },
        .context = &memory,
        .address = NES_RAM_START,
        .size = NES_RAM_MIRROR_SIZE,
    },
    [BUS_DEVICE_PRG_ROM] = {
        .events = {
            .on_clock_cycle = NULL,
            .on_read = cartridge_read,
            .on_write = cartridge_write,
        },
        .context = &cartridge,
        .address = NES_PRG_ROM_START,
        .size = NES_PRG_ROM_SIZE,
    },
};

status_t bus_registration()
{
    status_t status = STATUS_SUCCESS;

    for (int i = 0; i < NUM_BUS_DEVICES; i++)
    {
        status = bus_register_device(i, &g_bus_devices[i]);
        if (status != STATUS_SUCCESS)
        {
            NES_LOG(NES_ERROR, "bus_register_device failed with error %d for device %d", status, i);
            return status;
        }
    }
    return status;
}

status_t initialize_hardware()
{
    status_t status = STATUS_SUCCESS;

    status = memory_init(&memory);
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "memory_init failed with error %d", status);
        return status;
    }

    status = cpu_init(&cpu);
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

    status = cartridge_init(&cartridge, rom_file_path);
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "Failed with error %d", status);
        return -1;
    }

    status = bus_registration();
    if (status != STATUS_SUCCESS)
    {
        NES_LOG(NES_ERROR, "Bus registration failed with error %d", status);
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