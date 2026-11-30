// Author: Federica Sarnataro
// Description:
//   Driver of Simply-V for the Cortex-A9 #0 of the Zynq-7000 PS: the API used by the programs
//   on the PS, built on the CSR primitives (simplyv_csr_host.h).
//   All the addresses passed to the driver are addresses seen by the Simply-V CPU:
//   simplyv_host_ptr() gives the pointer to the same memory for the PS.

#ifndef SIMPLYV_HOST_H
#define SIMPLYV_HOST_H

#include <stdint.h>
#include "simplyv_csr_host.h"

// State of Simply-V (CSR_ST_IDLE, CSR_ST_BUSY, ...)
uint32_t simplyv_get_status(void);

// Name of a state, or of CSR_TIMEOUT, for the prints
const char *simplyv_status_name(uint32_t status);

// Pointer for the PS to an address seen by the Simply-V CPU
volatile uint32_t *simplyv_host_ptr(uint32_t cpu_addr);

// Stop the CPU (RESET CPU): Simply-V goes to IDLE
void simplyv_reset_cpu(void);

// Reset Simply-V (RESET ALL): the only way out of ERROR, Simply-V goes to BUSY
void simplyv_reset_all(void);

// Load a program in IDLE: LOAD PROGRAM with the boot address, then copy the memory image
// (the .bin, `words` 32-bit words) at the boot address and read it back.
// Returns the number of words that do not match. With words = 0 only the command is sent.
uint32_t simplyv_load_program(uint32_t boot_addr, const uint32_t *image, uint32_t words);

// Give the pointers to the input and output data in IDLE (LOAD INPUT DATA).
// The data must already be in memory.
void simplyv_load_input_data(uint32_t ptr_in, uint32_t ptr_out);

// Start the CPU from the boot address (RUN): Simply-V goes to BUSY
void simplyv_run(void);

// Wait for the end of the job, at most max_polls reads of STATUS.
// Returns CSR_ST_DONE, CSR_ST_ERROR, or CSR_TIMEOUT if Simply-V is still BUSY
uint32_t simplyv_wait(uint32_t max_polls);

#endif // SIMPLYV_HOST_H
