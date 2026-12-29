#include "nrom.h"

#include <stdlib.h>
#include <stdint.h>
#include "nes_memory_map.h"
#include "logger.h"

#include "cartridge.h"

status_t nrom_load(void* context, FILE* rom)
{
    status_t status = STATUS_SUCCESS;
    cartridge_t* cartridge = (cartridge_t*) context;

    if (cartridge == NULL || rom == NULL)
    {
        NES_LOG(NES_ERROR, "Invalid context pointer");
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        // The number of PRG-ROM banks must be 1 or 2 to be valid for NROM 
        if ((cartridge->prg_rom_banks == 0) || (cartridge->prg_rom_banks > 2))
        {
            NES_LOG(NES_ERROR, "Invalid number of PRG-ROM banks (%d banks)", cartridge->prg_rom_banks);
            status = STATUS_EINVALIDPARAMS;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        cartridge->prg_rom = calloc(cartridge->prg_rom_banks, NES_PRG_ROM_BANK_SIZE);

        if (cartridge->prg_rom == NULL)
        {
            NES_LOG(NES_ERROR, "Failed to allocate s_PRG_Bank");
            status = STATUS_EFAILURE;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        // Load PRG-ROM segments into bank.
        size_t prg_rom_size = NES_PRG_ROM_BANK_SIZE * cartridge->prg_rom_banks;
        size_t bytes_read = fread(cartridge->prg_rom, 1, prg_rom_size, rom);
        if (bytes_read != prg_rom_size)
        {
            NES_LOG(NES_ERROR, "Read %u of bytes instead of %u", (uint32_t)bytes_read, (uint32_t)prg_rom_size);
            status = STATUS_EFILEERROR;
            free(cartridge->prg_rom);
            cartridge->prg_rom = NULL;
        }
    }

    return status;
}

status_t nrom_read(void* context, uint16_t addr, uint8_t *data)
{
    status_t status = STATUS_SUCCESS;
    cartridge_t* cartridge = (cartridge_t*)context;

    if (context == NULL || data == NULL)
    {
        NES_LOG(NES_ERROR, "Received null pointer (context %p, data %p)", context, data);
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        if (cartridge->prg_rom == NULL)
        {
            NES_LOG(NES_ERROR, "Null PRG ROM pointer");
            status = STATUS_EINVALIDPARAMS;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        uint8_t* prg_rom = (uint8_t*)cartridge->prg_rom;
        if (cartridge->prg_rom_banks == 1)
        {
            *data = prg_rom[addr & 0x3FFF];
        }
        else
        {
            *data = prg_rom[addr & 0x7FFF];
        }
    }

    return status;
}

status_t nrom_write(void* context, uint16_t addr, uint8_t data)
{
    // Do nothing, as mapper 0 is purely read-only memory
    return STATUS_SUCCESS;
}
