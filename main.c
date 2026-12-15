#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>

#include "bus.h"
#include "cpu.h"
#include "memory.h"
#include "status.h"
#include "cartridge.h"

status_t initialize_hardware()
{
    status_t status = STATUS_SUCCESS;

    status = memory_init();
    if (status != STATUS_SUCCESS)
    {
        printf("memory_init failed with error %d\n", status);
        return status;
    }

    status = cpu_init();
    if (status != STATUS_SUCCESS)
    {
        printf("cpu_init failed with error %d\n", status);
        return status;
    }

    return status;
}

int main(int argc, char *argv[])
{
    status_t status = STATUS_SUCCESS;
    if (argc != 2)
    {
        printf("Incorrect number of arguments\n");
        return -1;
    }

    char* rom_file_path = argv[1];

    status = bus_init();
    if (status != STATUS_SUCCESS)
    {
        printf("bus_init failed with error %d\n", status);
        return -1;
    }

    printf("argc = %d\n", argc);

    status = cartridge_init(rom_file_path);
    if (status != STATUS_SUCCESS)
    {
        printf("Failed with error %d\n", status);
        return -1;
    }

    printf("argc = %d\n", argc);

    status = initialize_hardware();
    if (status != STATUS_SUCCESS)
    {
        printf("Hardware initialization failed with error %d\n", status);
        return -1;
    }

    while (true)
    {
        int status = bus_execute_clock_cycle();

        if (status != 0)
        {
            printf("Failed to execute CPU cycle\n");
            break;
        }
    }
}