#ifndef _MAPPER_H_
#define _MAPPER_H_

#include <stdint.h>
#include <stdio.h>

#include "status.h"

// Common util definitions for mapper implementations

#define INES_MAGIC_NUMBER   0x1A53454E

typedef enum {
    MAPPER_NROM = 0,
    NUM_MAPPERS,
} mapper_number_t;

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
    status_t (*mapper_load)(void* cartridge, FILE* rom);
    status_t (*mapper_read)(void* cartridge, uint16_t addr, uint8_t *data);
    status_t (*mapper_write)(void* cartridge, uint16_t addr, uint8_t data);
} mapper_api_t;

// Return the mapper functions corresponding to the mapper number.
// Returns null if mapper is unsupported
mapper_api_t* mapper_api_get(mapper_number_t mapper_number);

#endif