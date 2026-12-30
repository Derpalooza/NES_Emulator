#include "bus.h"

#include <string.h>
#include <stdbool.h>

#include "nes_memory_map.h"
#include "logger.h"

// List of callbacks for all registered devices
static bus_device_t g_devices[NUM_BUS_DEVICES] = {0};

status_t bus_init()
{
    // Reset global variables
    memset(g_devices, 0, sizeof(g_devices)); 

    return STATUS_SUCCESS;
}

status_t bus_read_byte(uint16_t addr, uint8_t* data)
{
    status_t status = STATUS_SUCCESS;
    bool address_is_mapped = false;

    if (data == NULL)
    {
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        for (uint32_t i = 0; i < NUM_BUS_DEVICES; i++)
        {
            uint16_t start_addr = g_devices[i].address;
            uint32_t end_addr = start_addr + g_devices[i].size;

            if ((addr >= start_addr) && (addr < end_addr))
            {
                address_is_mapped = true;

                status_t status_temp = STATUS_SUCCESS;
                if (g_devices[i].events.on_read != NULL)
                {
                    status_temp = g_devices[i].events.on_read(g_devices[i].context, addr, data);
                    if (status_temp != STATUS_SUCCESS)
                    {
                        status = status_temp;
                    }
                }
            }
        }

        if (!address_is_mapped)
        {
            NES_LOG(NES_ERROR, "Address 0x%x is not mapped to any device", addr);
            status = STATUS_EFAILURE;
        }
    }

    return status;
}

status_t bus_write_byte(uint16_t addr, uint8_t data)
{
    status_t status = STATUS_SUCCESS;
    bool address_is_mapped = false;

    for (uint32_t i = 0; i < NUM_BUS_DEVICES; i++)
    {
        uint16_t start_addr = g_devices[i].address;
        uint32_t end_addr = start_addr + g_devices[i].size;

        if ((addr >= start_addr) && (addr < end_addr))
        {
            address_is_mapped = true;

            if (g_devices[i].events.on_write != NULL)
            {
                status = g_devices[i].events.on_write(g_devices[i].context, addr, data);
            }
        }
    }

    if (!address_is_mapped)
    {
        NES_LOG(NES_ERROR, "Address 0x%x is not mapped to any device", addr);
        status = STATUS_EFAILURE;
    }

    return status;
}

status_t bus_register_device(bus_device_type_t device_type, const bus_device_t* device)
{
    if ((device_type >= NUM_BUS_DEVICES) || (device == NULL))
    {
        NES_LOG(NES_ERROR, "Invalid arguments provided");
        return STATUS_EINVALIDPARAMS;
    }

    if (device->size > NES_CPU_ADDR_SPACE - device->address)
    {
        NES_LOG(NES_ERROR, "Provided range for device %d overflows the address space (addr = 0x%x, size = %d)", device_type, device->address, device->size);
        return STATUS_EINVALIDPARAMS;
    }

    g_devices[device_type] = *device;

    return STATUS_SUCCESS;
}

status_t bus_execute_clock_cycle()
{
    status_t status = STATUS_SUCCESS;

    for (uint32_t i = 0; i < NUM_BUS_DEVICES; i++)
    {
        if (g_devices[i].events.on_clock_cycle != NULL)
        {
            status_t status_temp = g_devices[i].events.on_clock_cycle(g_devices[i].context);
            if (status_temp != STATUS_SUCCESS)
            {
                NES_LOG(NES_ERROR, "on_clock_cycle() failed for device %d with error %d", i, status_temp);
                status = STATUS_EFAILURE;
            }
        }
    }

    return status;
}
