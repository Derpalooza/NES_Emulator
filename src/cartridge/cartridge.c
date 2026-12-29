#include "cartridge.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "mapper.h"
#include "logger.h"

status_t cartridge_init(cartridge_t* cartridge, const char* rom_file_path)
{
    status_t status = STATUS_SUCCESS;
    INES_Header_t header = {0};
    FILE *file = NULL;
    size_t bytes_read = 0;
    uint8_t mapper_number = 0;

    if (rom_file_path == NULL || cartridge == NULL)
    {
        NES_LOG(NES_ERROR, "Invalid parameters/file path");
        status = STATUS_EINVALIDPARAMS;
    }
    else
    {
        memset(cartridge, 0x0, sizeof(cartridge_t));
    }

    if (status == STATUS_SUCCESS)
    {
        file = fopen(rom_file_path, "rb");
        if (file == NULL) {
            NES_LOG(NES_ERROR, "Unable to open %s", rom_file_path);
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        // Read iNES header        
        bytes_read = fread(&header, 1, sizeof(INES_Header_t), file);
        if (bytes_read != sizeof(INES_Header_t))
        {
            NES_LOG(NES_ERROR, "Read %u of bytes from %s ROM header instead of %u", (uint32_t)bytes_read, rom_file_path, (uint32_t)sizeof(INES_Header_t));
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        if (INES_MAGIC_NUMBER != header.magic_number)
        {
            NES_LOG(NES_ERROR, "%s is not a valid iNES ROM", rom_file_path);
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        NES_LOG(NES_DEBUG, "Magic number = 0x%x", header.magic_number);
        NES_LOG(NES_DEBUG, "PRG ROM size = %d", header.prg_rom_size);
        NES_LOG(NES_DEBUG,"CHR ROM size = %d", header.chr_rom_size);

        cartridge->prg_rom_banks = header.prg_rom_size;
        cartridge->chr_rom_banks = header.chr_rom_size;

        // Eventually, we'll use this as an index to locate the proper mapper function. For now, this does nothing
        // since we're defaulting to mapper 0 anyway
        mapper_number = (header.ctrl2 & 0xF0) | ((header.ctrl1 >> 4) & 0xF);
        NES_LOG(NES_DEBUG, "Mapper number = %d", mapper_number);
    }

    if (status == STATUS_SUCCESS)
    {
        mapper_api_t* mapper_api = mapper_api_get(mapper_number);

        if (mapper_number >= NUM_MAPPERS ||
            mapper_api == NULL ||
            mapper_api->mapper_load == NULL ||
            mapper_api->mapper_read == NULL ||
            mapper_api->mapper_write == NULL)
        {
            NES_LOG(NES_ERROR, "Unsupported mapper %d", mapper_number);
            status = STATUS_EINVALIDPARAMS;
        }
        else
        {
            status = mapper_api->mapper_load(cartridge, file);
            if (status != STATUS_SUCCESS)
            {
                NES_LOG(NES_ERROR, "nrom_load failed with rc = %d", status);
            }
            else
            { 
                cartridge->mapper_ops = mapper_api;
            }
        }
    }
    
    if (file != NULL)
    {
        fclose(file);
    }

    return status;
}

status_t cartridge_read(cartridge_t* cartridge, uint16_t addr, uint8_t *data)
{
    status_t status = STATUS_SUCCESS;

    if (data == NULL)
    {
        NES_LOG(NES_ERROR, "Data pointer is null");
        status = STATUS_EINVALIDPARAMS;
    }
    else if (cartridge == NULL || cartridge->mapper_ops == NULL || cartridge->mapper_ops->mapper_read == NULL)
    {
        NES_LOG(NES_ERROR, "Mapper not properly initialized");
        status = STATUS_EINVALIDPARAMS;
    }
    else
    {
        status = cartridge->mapper_ops->mapper_read(cartridge, addr, data);
    }
    return status;
}

status_t cartridge_write(cartridge_t* cartridge, uint16_t addr, uint8_t data)
{
    status_t status = STATUS_SUCCESS;
    if (cartridge == NULL || cartridge->mapper_ops == NULL || cartridge->mapper_ops->mapper_write == NULL)
    {
        NES_LOG(NES_ERROR, "Mapper not properly initialized");
        status = STATUS_EINVALIDPARAMS;
    }
    else {
        status = cartridge->mapper_ops->mapper_write(cartridge, addr, data);
    }

    return status;
}

status_t cartridge_deinit(cartridge_t* cartridge)
{
    status_t status = STATUS_SUCCESS;

    if (cartridge == NULL)
    {
        NES_LOG(NES_ERROR, "NULL cartridge pointer");
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        if (cartridge->prg_rom != NULL)
        {
            free(cartridge->prg_rom);
            cartridge->prg_rom = NULL;
        }

        if (cartridge->chr_rom != NULL)
        {
            free(cartridge->chr_rom);
            cartridge->chr_rom = NULL;
        }

        memset(cartridge, 0x0, sizeof(cartridge_t));
    }

    return status;
}