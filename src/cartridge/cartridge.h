#ifndef _CARTRIDGE_H_
#define _CARTRIDGE_H_

#include "status.h"
#include <stdint.h>

#include "mapper.h"

typedef struct
{
	mapper_api_t*   mapper_ops;         // Mapper API
	void*		    prg_rom;            // Buffer containing PRG ROM Banks
	void*		    chr_rom;            // Buffer containing CHR ROM Banks
	uint8_t		    prg_rom_banks;      // Number of PRG ROM banks
	uint8_t		    chr_rom_banks;      // Number of CHR ROM banks
} cartridge_t;

// Load ROM from the specified file into cartridge memory
status_t cartridge_init(cartridge_t* cartridge, const char* rom_file_path);

status_t cartridge_read(cartridge_t* cartridge, uint16_t addr, uint8_t *data);

status_t cartridge_write(cartridge_t* cartridge, uint16_t addr, uint8_t data);

status_t cartridge_deinit(cartridge_t* cartridge);

#endif