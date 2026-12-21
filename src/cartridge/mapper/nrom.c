#include "nrom.h"

#include <stdlib.h>
#include <stdint.h>
#include "nes_memory_map.h"
#include "logger.h"

static uint8_t* s_PRG_Bank = NULL;
static uint8_t s_num_PRG_Banks = 0;

status_t nrom_load(FILE* rom, INES_Header_t* header)
{
    status_t status = STATUS_SUCCESS;

    // The number of PRG-ROM banks must be 1 or 2 to be valid for NROM 
    if ((header->prg_rom_size == 0) || (header->prg_rom_size > 2))
    {
        NES_LOG(NES_ERROR, "Invalid number of PRG-ROM banks (%d banks)", header->prg_rom_size);
        status = STATUS_EINVALIDPARAMS;
    }

    s_num_PRG_Banks = header->prg_rom_size;

    if (status == STATUS_SUCCESS)
    {
        s_PRG_Bank = calloc(s_num_PRG_Banks, NES_PRG_ROM_BANK_SIZE);

        if (s_PRG_Bank == NULL)
        {
            NES_LOG(NES_ERROR, "Failed to allocate s_PRG_Bank");
            status = STATUS_EFAILURE;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        // Load PRG-ROM segments into bank.
        size_t prg_rom_size = NES_PRG_ROM_BANK_SIZE * s_num_PRG_Banks;
        size_t bytes_read = fread(s_PRG_Bank, 1, prg_rom_size, rom);
        if (bytes_read != prg_rom_size)
        {
            NES_LOG(NES_ERROR, "Read %u of bytes instead of %u", (uint32_t)bytes_read, (uint32_t)prg_rom_size);
            status = STATUS_EFILEERROR;
            free(s_PRG_Bank);
        }
    }

    return status;
}

status_t nrom_read(uint16_t addr, uint8_t *data)
{
    status_t status = STATUS_SUCCESS;

    if (data == NULL)
    {
        status = STATUS_EINVALIDPARAMS;
        NES_LOG(NES_ERROR, "Invalid data pointer");
    }
    else
    {
        if (s_num_PRG_Banks == 1)
        {
            *data = s_PRG_Bank[addr & 0x3FFF];
        }
        else
        {
            *data = s_PRG_Bank[addr & 0x7FFF];
        }
        
    }

    return status;
}

status_t nrom_write(uint16_t addr, uint8_t data)
{
    // Do nothing, as mapper 0 is purely read-only memory
    return STATUS_SUCCESS;
}
