#include "bus.h"

#include <stdio.h>
#include <string.h>

#include "logger.h"

#define RAM_SIZE            0x800
#define NUM_PPU_REGISTERS   8
#define NUM_APU_REGISTERS   0x20
#define EXPANSION_ROM_SIZE  0x2000
#define SRAM_SIZE           0x2000

// Holds stub buffers for any unimplemented hardware devices
typedef struct
{
    uint8_t PPU_Registers[NUM_PPU_REGISTERS];
    uint8_t APU_Registers[NUM_APU_REGISTERS];
    uint8_t Expansion_ROM[EXPANSION_ROM_SIZE];
    uint8_t SRAM[SRAM_SIZE];
} Memory_t;

// Global memory instance
static Memory_t g_memory = {0};

// List of callbacks for all registered devices
static bus_device_t g_devices[NUM_BUS_DEVICES] = {0};

// Currently, not all HW devices have been implemented, so we need to keep a pointer to the stub memory
// to preserve reads and writes for the time being
// TODO: Once all devices have been implemented, get rid of this and use the callbacks directly
typedef struct
{
    bus_device_type_t   device;
    uint8_t*            fallback;
} bus_route_t;

// Decode a CPU address into the owning device and the corresponding fallback storage
static bus_route_t s_decode_address(uint16_t addr)
{
    bus_route_t route;

    if (addr < 0x2000)
    {
        // The address lies in RAM. Use the lower 11 bits to simulate mirroring
        route.device   = BUS_DEVICE_RAM;
        route.fallback = NULL;
    }
    else if (addr < 0x4000)
    {
        // The address targets the PPU I/O registers. Use lower 3 bits to simulate mirroring
        route.device   = BUS_DEVICE_PPU;
        route.fallback = &g_memory.PPU_Registers[addr & 0x7];
    }
    else if (addr < 0x4020)
    {
        // The address targets the APU I/O registers
        route.device   = BUS_DEVICE_APU;
        route.fallback = &g_memory.APU_Registers[addr & 0x1F];
    }
    else if (addr < 0x6000)
    {
        // The address lies in the Expansion ROM
        route.device   = BUS_DEVICE_EXPANSION_ROM;
        route.fallback = &g_memory.Expansion_ROM[addr & 0x1FFF];
    }
    else if (addr < 0x8000)
    {
        // The address lies in SRAM
        route.device   = BUS_DEVICE_SRAM;
        route.fallback = &g_memory.SRAM[addr & 0x1FFF];
    }
    else
    {
        // The address lies in the PRG-ROM
        route.device   = BUS_DEVICE_PRG_ROM;
        route.fallback = NULL;
    }

    return route;
}

status_t bus_init()
{
    // Reset global variables
    memset(&g_memory, 0, sizeof(Memory_t));
    memset(g_devices, 0, sizeof(g_devices)); 

    return STATUS_SUCCESS;
}

status_t bus_read_byte(uint16_t addr, uint8_t* data)
{
    status_t status = STATUS_SUCCESS;

    if (data == NULL)
    {
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        bus_route_t route = s_decode_address(addr);
        if (g_devices[route.device].events.on_read != NULL)
        {
            status = g_devices[route.device].events.on_read(g_devices[route.device].context, addr, data);
        }
        else if (route.fallback != NULL)
        {
            // Not all devices have been implemented, so reroute to stub buffer for unimplemented devices
            *data = *route.fallback;
        }
        else
        {
            NES_LOG(NES_ERROR, "on_read() callback is null for device %d", route.device);
            status = STATUS_EINVALIDPARAMS;
        }
    }

    return status;
}

status_t bus_write_byte(uint16_t addr, uint8_t data)
{
    status_t status = STATUS_SUCCESS;

    bus_route_t route = s_decode_address(addr);
    if (g_devices[route.device].events.on_write != NULL)
    {
        return g_devices[route.device].events.on_write(g_devices[route.device].context, addr, data);
    }
    else if (route.fallback != NULL)
    {
        // Not all devices have been implemented, so reroute to stub buffer for unimplemented devices
        *route.fallback = data;
    }
    else
    {
        NES_LOG(NES_ERROR, "on_write() callback is null for device %d", route.device);
        status = STATUS_EINVALIDPARAMS;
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

    g_devices[device_type].events.on_clock_cycle = device->events.on_clock_cycle;
    g_devices[device_type].events.on_read = device->events.on_read;
    g_devices[device_type].events.on_write =  device->events.on_write;
    g_devices[device_type].context =  device->context;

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
