#include "bus.h"

#include <stdio.h>
#include <string.h>

#define RAM_SIZE            0x800
#define NUM_PPU_REGISTERS   8
#define NUM_APU_REGISTERS   0x20
#define EXPANSION_ROM_SIZE  0x2000
#define SRAM_SIZE           0x2000
#define PRG_ROM_SIZE        0x4000

#define INES_MAGIC_NUMBER   0x1A53454E

typedef struct 
{
    uint32_t    magic_number;
    uint8_t     prg_rom_size;
    uint8_t     chr_rom_size;
    uint8_t     ctrl1;
    uint8_t     ctrl2;
    uint8_t     padding[7];     // Last 7 bytes of the header are reserved for future upgrades
} INES_Header_t;

// Holds stub buffers for any unimplemented hardware devices
typedef struct
{
    uint8_t PPU_Registers[NUM_PPU_REGISTERS];
    uint8_t APU_Registers[NUM_APU_REGISTERS];
    uint8_t Expansion_ROM[EXPANSION_ROM_SIZE];
    uint8_t SRAM[SRAM_SIZE];
    uint8_t PRG_ROM_Lower_Bank[PRG_ROM_SIZE];
    uint8_t PRG_ROM_Upper_Bank[PRG_ROM_SIZE];
} Memory_t;

// Global memory instance
static Memory_t g_memory = {0};

// List of callbacks for all registered devices
static bus_events_t g_device_events[NUM_BUS_DEVICES] = {0};

// Currently, not all HW devices have been implemented, so we need to keep a pointer to the stub memory
// to preserve reads and writes for the time being
// TODO: Once all devices have been implemented, get rid of this and use the callbacks directly
typedef struct
{
    bus_device_t device;
    uint8_t*     fallback;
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
    else if (addr < 0xC000)
    {
        // The address lies in the PRG-ROM lower bank
        route.device   = BUS_DEVICE_PRG_ROM;
        route.fallback = &g_memory.PRG_ROM_Lower_Bank[addr & 0x3FFF];
    }
    else
    {
        // The address lies in the PRG-ROM upper bank
        route.device   = BUS_DEVICE_PRG_ROM;
        route.fallback = &g_memory.PRG_ROM_Upper_Bank[addr & 0x3FFF];
    }

    return route;
}

status_t bus_init()
{
    // Reset global variables
    memset(&g_memory, 0, sizeof(Memory_t));
    memset(g_device_events, 0, sizeof(g_device_events)); 

    return STATUS_SUCCESS;
}

status_t bus_load_rom(char* rom_file_path)
{
    if (rom_file_path == NULL)
    {
        printf("Invalid parameters/file path\n");
        return STATUS_EINVALIDPARAMS;
    }

    FILE *file = fopen(rom_file_path, "rb");
    if (file == NULL) {
        printf("Error: Unable to open %s\n", rom_file_path);
        return STATUS_EFILEERROR;
    }

    // Read iNES header
    INES_Header_t header = {0};
    size_t bytes_read = fread(&header, 1, sizeof(INES_Header_t), file);
    if (bytes_read != sizeof(INES_Header_t))
    {
        printf("Error: Read %d of bytes from %s ROM header instead of %d\n", bytes_read, rom_file_path, sizeof(INES_Header_t));
        return STATUS_EFILEERROR;
    }

    if (INES_MAGIC_NUMBER != header.magic_number)
    {
        printf("Error: %s is not a valid iNES ROM\n", rom_file_path);
        return STATUS_EFILEERROR;
    }

    printf("Magic number = 0x%x\n", header.magic_number);
    printf("PRG ROM size = %d\n", header.prg_rom_size);
    printf("CHR ROM size = %d\n", header.chr_rom_size);

    // TODO: Until mappers are supported, default to mapper 0 behavior
    uint8_t mapper_number = (header.ctrl1 & 0xF0) | ((header.ctrl1 >> 4) & 0xF);
    printf("Mapper number = %d\n", mapper_number);

    if (mapper_number != 0)
    {
        printf("Error: Mapper numbers other than 0 are currently unsupported");
        return STATUS_EINVALIDPARAMS;
    }
    else if ((header.prg_rom_size == 0) || (header.prg_rom_size > 2))
    {
        printf("Error: Invalid number of PRG-ROM banks (%d banks)", header.prg_rom_size);
        return STATUS_EINVALIDPARAMS;
    }

    // Load PRG-ROM segments into lower bank.
    bytes_read = fread(g_memory.PRG_ROM_Lower_Bank, 1, PRG_ROM_SIZE, file);
    if (bytes_read != PRG_ROM_SIZE)
    {
        printf("Error: Read %d of bytes instead of %d\n", bytes_read, PRG_ROM_SIZE);
        return STATUS_EFILEERROR;
    }

    if (header.prg_rom_size == 2)
    {
        // If there is another segment, load it into the upper bank
        bytes_read = fread(g_memory.PRG_ROM_Upper_Bank, 1, PRG_ROM_SIZE, file);
        if (bytes_read != PRG_ROM_SIZE)
        {
            printf("Error: Read %d of bytes instead of %d\n", bytes_read, PRG_ROM_SIZE);
            return STATUS_EFILEERROR;
        }
    }
    else
    {
        // Copy lower bank into upper bank
        memcpy(g_memory.PRG_ROM_Upper_Bank, g_memory.PRG_ROM_Lower_Bank, PRG_ROM_SIZE);
    }

    fclose(file);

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
        if (g_device_events[route.device].on_read != NULL)
        {
            status = g_device_events[route.device].on_read(addr, data);
        }
        else if (route.fallback != NULL)
        {
            // Not all devices have been implemented, so reroute to stub buffer for unimplemented devices
            *data = *route.fallback;
        }
        else
        {
            printf("Error: on_read() callback is null for device %d\n", route.device);
            status = STATUS_EINVALIDPARAMS;
        }
    }

    return status;
}

status_t bus_write_byte(uint16_t addr, uint8_t data)
{
    status_t status = STATUS_SUCCESS;

    bus_route_t route = s_decode_address(addr);
    if (g_device_events[route.device].on_write != NULL)
    {
        return g_device_events[route.device].on_write(addr, data);
    }
    else if (route.fallback != NULL)
    {
        // Not all devices have been implemented, so reroute to stub buffer for unimplemented devices
        *route.fallback = data;
    }
    else
    {
        printf("Error: on_write() callback is null for device %d\n", route.device);
        status = STATUS_EINVALIDPARAMS;
    }

    return status;
}

status_t bus_register_device(bus_device_t device_type, const bus_events_t *callbacks)
{
    if ((device_type >= NUM_BUS_DEVICES) || (callbacks == NULL))
    {
        printf("Invalid arguments provided\n");
        return STATUS_EINVALIDPARAMS;
    }

    g_device_events[device_type].on_clock_cycle = callbacks->on_clock_cycle;
    g_device_events[device_type].on_read = callbacks->on_read;
    g_device_events[device_type].on_write =  callbacks->on_write;

    return STATUS_SUCCESS;
}

status_t bus_execute_clock_cycle()
{
    status_t status = STATUS_SUCCESS;

    for (uint32_t i = 0; i < NUM_BUS_DEVICES; i++)
    {
        if (g_device_events[i].on_clock_cycle != NULL)
        {
            status_t status_temp = g_device_events[i].on_clock_cycle();
            if (status_temp != STATUS_SUCCESS)
            {
                printf("Error: on_clock_cycle() failed for device %d with error %d\n", i, status_temp);
                status = STATUS_EFAILURE;
            }
        }
    }

    return status;
}
