#ifndef _MEMORY_H_
#define _MEMORY_H_

#include <stdint.h>
#include "status.h"
#include "nes_memory_map.h"

typedef struct
{
    uint8_t RAM[NES_RAM_SIZE];
} memory_t;

status_t memory_init(memory_t* memory);
status_t memory_read(memory_t* memory, uint16_t addr, uint8_t *data);
status_t memory_write(memory_t* memory, uint16_t addr, uint8_t data);

#endif