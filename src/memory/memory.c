#include "memory.h"

#include <string.h>
#include <stdio.h>

#include "nes_memory_map.h"
#include "logger.h"

// For RAM, mirroring can be implemented by taking the lower 11 bits of the address
#define MIRROR_ADDRESS(addr)    ((uint16_t)((addr) & 0x7FF))

static uint8_t s_RAM[NES_RAM_SIZE] = {0};

status_t memory_init(void)
{
    memset(s_RAM, 0x0, NES_RAM_SIZE);

    return STATUS_SUCCESS;
}

status_t memory_read(uint16_t addr, uint8_t *data)
{
    if (data == NULL)
    {
        NES_LOG(NES_ERROR, "data pointer is null");
        return STATUS_EINVALIDPARAMS;
    }
    if (addr > NES_RAM_MIRROR_END)
    {
        // If the address lies outside the RAM mirror range, then ignore the read
        return STATUS_SUCCESS;
    }

    *data = s_RAM[MIRROR_ADDRESS(addr)];
    return STATUS_SUCCESS;
}

status_t memory_write(uint16_t addr, uint8_t data)
{
    if (addr > NES_RAM_MIRROR_END)
    {
        // If the address lies outside the RAM mirror range, then ignore the read
        return STATUS_SUCCESS;
    }

    s_RAM[MIRROR_ADDRESS(addr)] = data;
    return STATUS_SUCCESS;
}
