#ifndef _CPU_H_
#define _CPU_H_

#include <stdint.h>
#include "status.h"

typedef union
{
    uint16_t addr;
    struct
    {
        uint8_t low_byte;
        uint8_t high_byte;
    } bytes;
} cpu_addr_t;

typedef struct
{
    // Registers
    cpu_addr_t  PC;     // Program Counter
    uint8_t     SP;     // Stack Pointer
    uint8_t     A;      // Accumulator Register
    uint8_t     X;      // Index Regster X
    uint8_t     Y;      // Index Register Y
    uint8_t     P;      // Processor Status Register

    // Tracking data
    uint32_t    cycle_count;
    uint32_t    state;                  // Current point in the opcode state machine
    uint8_t     current_opcode;         // Holds the opcode currently being processed
    uint8_t     current_opcode_cycles;  // Number of cycles that were spent processing the current opcode
    cpu_addr_t  effective_address;      // Address of the opcode operand
    uint16_t    operand;                // Store operand obtained from opcode
} cpu_t;

// Put CPU to initial state
status_t cpu_init(cpu_t* cpu);

// Advance the CPU by one cycle
status_t cpu_execute_cycle(cpu_t* cpu);

#endif