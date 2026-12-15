#ifndef _NROM_H_
#define _NROM_H_

// Implements the interface for Mapper 0 (NROM)

#include <stdio.h>
#include <stdint.h>
#include "status.h"
#include "mapper.h"

status_t nrom_load(FILE* rom, INES_Header_t* header);
status_t nrom_read(uint16_t addr, uint8_t *data);
status_t nrom_write(uint16_t addr, uint8_t data);

#endif