#ifndef _MAPPER_H_
#define _MAPPER_H_

#include "status.h"
#include <stdint.h>
#include <stdio.h>

// Common util definitions for mapper implementations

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

typedef struct {
    status_t (*mapper_load)(FILE* rom, INES_Header_t* header);
    status_t (*mapper_read)(uint16_t addr, uint8_t *data);
    status_t (*mapper_write)(uint16_t addr, uint8_t data);
} mapper_api_t;


// API for Mapper 0 (NROM)
status_t nrom_load(FILE* rom, INES_Header_t* header);
status_t nrom_read(uint16_t addr, uint8_t *data);
status_t nrom_write(uint16_t addr, uint8_t data);
#endif