#include "cartridge.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "bus.h"
#include "mapper.h"

status_t cartridge_init(const char* rom_file_path)
{
    status_t status = STATUS_SUCCESS;
    INES_Header_t header = {0};
    FILE *file = NULL;
    size_t bytes_read = 0;
    uint8_t mapper_number = 0;
    mapper_api_t* mapper_table = NULL;

    if (rom_file_path == NULL)
    {
        printf("Invalid parameters/file path\n");
        status = STATUS_EINVALIDPARAMS;
    }

    if (status == STATUS_SUCCESS)
    {
        file = fopen(rom_file_path, "rb");
        if (file == NULL) {
            printf("Error: Unable to open %s\n", rom_file_path);
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        // Read iNES header        
        bytes_read = fread(&header, 1, sizeof(INES_Header_t), file);
        if (bytes_read != sizeof(INES_Header_t))
        {
            printf("Error: Read %d of bytes from %s ROM header instead of %d\n", bytes_read, rom_file_path, sizeof(INES_Header_t));
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        if (INES_MAGIC_NUMBER != header.magic_number)
        {
            printf("Error: %s is not a valid iNES ROM\n", rom_file_path);
            status = STATUS_EFILEERROR;
        }
    }

    if (status == STATUS_SUCCESS)
    {
        printf("Magic number = 0x%x\n", header.magic_number);
        printf("PRG ROM size = %d\n", header.prg_rom_size);
        printf("CHR ROM size = %d\n", header.chr_rom_size);

        // Eventually, we'll use this as an index to locate the proper mapper function. For now, this does nothing
        // since we're defaulting to mapper 0 anyway
        mapper_number = (header.ctrl2 & 0xF0) | ((header.ctrl1 >> 4) & 0xF);
        printf("Mapper number = %d\n", mapper_number);
    }

    if (status == STATUS_SUCCESS)
    {
        mapper_table = mapper_api_get(mapper_number);

        if (mapper_number >= NUM_MAPPERS ||
            mapper_table == NULL ||
            mapper_table->mapper_load == NULL ||
            mapper_table->mapper_read == NULL ||
            mapper_table->mapper_write == NULL)
        {
            printf("Error: Unsupported mapper %d\n", mapper_number);
            status = STATUS_EINVALIDPARAMS;
        }
        else
        {
            status = mapper_table->mapper_load(file, &header);
            if (status != STATUS_SUCCESS)
            {
                printf("Error: nrom_load failed with rc = %d\n", status);
            }
        }
    }

    if (status == STATUS_SUCCESS)
    {
        bus_events_t mapper_events = {
            .on_clock_cycle = NULL,
            .on_read = mapper_table->mapper_read,
            .on_write = mapper_table->mapper_write
        };

        status = bus_register_device(BUS_DEVICE_PRG_ROM, &mapper_events);
        if (status != STATUS_SUCCESS)
        {
            printf("Error: bus_register_device failed with rc = %d\n", status);
        }
    }

    
    if (file != NULL)
    {
        fclose(file);
    }

    return status;
}
