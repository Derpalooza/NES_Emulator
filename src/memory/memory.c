#include "memory.h"

#include <string.h>
#include <stdio.h>

#include "nes_memory_map.h"
#include "logger.h"

// For RAM, mirroring can be implemented by taking the lower 11 bits of the address
#define MIRROR_ADDRESS(addr)    ((uint16_t)((addr) & 0x7FF))

status_t memory_init(memory_t* memory)
{
    if (memory == NULL)
    {
        NES_LOG(NES_ERROR, "Received null pointer");
        return STATUS_EINVALIDPARAMS;
    }

    memset(memory->RAM, 0x0, NES_RAM_SIZE);

    return STATUS_SUCCESS;
}

status_t memory_read(memory_t* memory, uint16_t addr, uint8_t *data)
{
    if (data == NULL || memory == NULL)
    {
        NES_LOG(NES_ERROR, "Received null pointer");
        return STATUS_EINVALIDPARAMS;
    }
    else if (addr > NES_RAM_MIRROR_END)
    {
        // If the address lies outside the RAM mirror range, then ignore the read
        return STATUS_SUCCESS;
    }

    *data = memory->RAM[MIRROR_ADDRESS(addr)];
    return STATUS_SUCCESS;
}

status_t memory_write(memory_t* memory, uint16_t addr, uint8_t data)
{
    if (memory == NULL)
    {
        NES_LOG(NES_ERROR, "Received null pointer");
        return STATUS_EINVALIDPARAMS;
    }
    else if (addr > NES_RAM_MIRROR_END)
    {
        // If the address lies outside the RAM mirror range, then ignore the read
        return STATUS_SUCCESS;
    }

    memory->RAM[MIRROR_ADDRESS(addr)] = data;
    return STATUS_SUCCESS;
}
