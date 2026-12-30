#ifndef _BUS_H_
#define _BUS_H_

// Bus implementation for NES system

#include <stdint.h>

#include "status.h"

typedef struct {
    status_t (*on_clock_cycle)(void *context);
    status_t (*on_read)(void *context, uint16_t addr, uint8_t *data);
    status_t (*on_write)(void *context, uint16_t addr, uint8_t data);
} bus_events_t;

typedef enum
{
    BUS_DEVICE_CPU = 0,
    BUS_DEVICE_RAM,
    BUS_DEVICE_PRG_ROM,
    NUM_BUS_DEVICES,
} bus_device_type_t;

// TODO: Some devices like the PPU and APU have registers that are mapped to non-contiguous
// regions. Will need to support more than one addr/size pair per bus device in the future 
typedef struct
{
    bus_events_t    events;
    void*           context;
    uint16_t        address;        // Address on the bus that the device is mapped to
    uint16_t        size;           // Size of the mapped region (Set to 0 if the device is not memory mapped)
} bus_device_t;

// Initialize the bus before operation
status_t bus_init(void);

// Devices mapped to the NES are sensitive to reads, writes, and clock cycles. Each device registered to the
// bus must provide implementations for the events it wants to subscribe to
status_t bus_register_device(bus_device_type_t device_type, const bus_device_t* device);

// Read a byte from the specified address
status_t bus_read_byte(uint16_t addr, uint8_t* data);

// Write a byte to the specified address
status_t bus_write_byte(uint16_t addr, uint8_t data);

// Advance the system by one clock cycle and drive all devices currently subscribing to the clock
status_t bus_execute_clock_cycle(void);

#endif