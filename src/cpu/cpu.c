#include "cpu.h"

#include <stdio.h>
#include <string.h>

#include "cpu_internal.h"

#include "opcode.h"
#include "bus.h"
#include "logger.h"

// TODO: The ROM start address will be read directly from the reset vector for now. But this needs to change
//       once interrupts are properly implemented
#define CPU_RESET_VECTOR                   0xFFFC
#define STACK_POINTER_RESET                0x00

status_t cpu_init(cpu_t* cpu)
{
    status_t status = STATUS_SUCCESS;
    uint8_t start_addr_lower = 0;
    uint8_t start_addr_upper = 0;

    if (cpu == NULL)
    {
        NES_LOG(NES_ERROR, "NULL CPU pointer");
        status = STATUS_EINVALIDPARAMS;
    }
    else
    {
        memset(cpu, 0x0, sizeof(cpu_t));
    }

    if (status == STATUS_SUCCESS)
    {
        status = bus_read_byte(CPU_RESET_VECTOR, &start_addr_lower);
        if (status != STATUS_SUCCESS)
        {
            NES_LOG(NES_ERROR, "bus_read_byte failed with status = %d", status);
        }
    }

    if (status == STATUS_SUCCESS)
    {
        status = bus_read_byte(CPU_RESET_VECTOR+1, &start_addr_upper);
        if (status != STATUS_SUCCESS)
        {
            NES_LOG(NES_ERROR, "bus_read_byte failed with status = %d", status);
        }
    }

    if (status == STATUS_SUCCESS)
    {
        cpu->PC.bytes.high_byte = start_addr_upper;
        cpu->PC.bytes.low_byte = start_addr_lower;

        NES_LOG(NES_DEBUG, "Reset address == 0x%x", cpu->PC.addr);

        cpu->SP = STACK_POINTER_RESET;

        cpu->A = 0;
        cpu->X = 0;
        cpu->Y = 0;
        cpu->P = STATUS_UNUSED_MASK;

        cpu->state = CPU_STATE_FETCH;
        cpu->cycle_count = 0;

        cpu->current_opcode_cycles = 0;
        cpu->operand = 0;
    }

    return status;
}

status_t cpu_execute_cycle(cpu_t* cpu)
{
    status_t status = STATUS_SUCCESS;

    if (cpu == NULL)
    {
        NES_LOG(NES_ERROR, "NULL cpu pointer");
        return STATUS_EINVALIDPARAMS;
    }

    if (cpu->state == CPU_STATE_FETCH)
    {
        // Grab and save the next opcode
        status = bus_read_byte(cpu->PC.addr, &cpu->current_opcode);
        if (status != STATUS_SUCCESS)
        {
            NES_LOG(NES_ERROR, "bus_read_byte failed with status = %d", status);
            return status;
        }

        cpu->current_opcode_cycles = 0;
    }

    NES_LOG(NES_DEBUG, "PC = 0x%04x, opcode = 0x%02x, status = 0x%02x, X = 0x%02x, Y = 0x%02x, A = 0x%02x, stack = 0x%02x, state = %d",
        cpu->PC.addr, cpu->current_opcode, cpu->P, cpu->X, cpu->Y, cpu->A, cpu->SP, cpu->state);

    opcode_t opcode_fn = get_opcode_jump_table(cpu->current_opcode);
    if (opcode_fn == NULL)
    {
        NES_LOG(NES_ERROR, "Invalid opcode 0x%02x", cpu->current_opcode);
        return STATUS_EINVALIDPARAMS;
    }
    else
    {
        status = opcode_fn(cpu);
        if (status != STATUS_SUCCESS)
        {
            NES_LOG(NES_ERROR, "Running opcode failed with status = %d", status);
            return status;
        }
    }

    
    cpu->cycle_count++;
    cpu->current_opcode_cycles++;

    if (cpu->state == CPU_STATE_FETCH)
    {
        NES_LOG(NES_DEBUG, "Took %d cycles", cpu->current_opcode_cycles);
    }
    return 0;
}