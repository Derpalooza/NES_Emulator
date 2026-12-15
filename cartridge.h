#ifndef _CARTRIDGE_H_
#define _CARTRIDGE_H_

#include "status.h"

// Load ROM from the specified file into cartridge memory
status_t cartridge_init(const char* rom_file_path);

#endif