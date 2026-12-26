#ifndef _CARTRIDGE_H_
#define _CARTRIDGE_H_

#include "status.h"
#include <stdint.h>

// Load ROM from the specified file into cartridge memory
status_t cartridge_init(const char* rom_file_path);

status_t cartridge_read(uint16_t addr, uint8_t *data);

status_t cartridge_write(uint16_t addr, uint8_t data);

#endif