// Author: Federica Sarnataro
// Description: primitives of the Simply-V CSR for the Zynq-7000 PS, see simplyv_csr_host.h.

#include "simplyv_csr_host.h"

// Write a register (never STATUS)
static void csr_host_write(uint32_t offset, uint32_t value)
{
    *(volatile uint32_t *)(CSR_HOST_BASEADDR + offset) = value;
}

uint32_t csr_status(void)
{
    return *(volatile uint32_t *)(CSR_HOST_BASEADDR + CSR_OFF_STATUS);
}

void csr_reset_cpu(void)
{
    csr_host_write(CSR_OFF_COMMAND, CSR_CMD_RESET_CPU);
}

void csr_load_program(uint32_t boot_addr)
{
    csr_host_write(CSR_OFF_COMMAND, CSR_CMD_LOAD_PROGRAM);
    csr_host_write(CSR_OFF_BOOT_ADDR, boot_addr);
}

void csr_load_input_data(uint32_t ptr_in, uint32_t ptr_out)
{
    csr_host_write(CSR_OFF_COMMAND, CSR_CMD_LOAD_INPUT_DATA);
    csr_host_write(CSR_OFF_PTR_IN, ptr_in);
    csr_host_write(CSR_OFF_PTR_OUT, ptr_out);
}

void csr_run(void)
{
    csr_host_write(CSR_OFF_COMMAND, CSR_CMD_RUN);
}

void csr_reset_all(void)
{
    csr_host_write(CSR_OFF_COMMAND, CSR_CMD_RESET_ALL);
}

uint32_t csr_wait(uint32_t max_polls)
{
    uint32_t status;
    for (uint32_t i = 0; i < max_polls; i++) {
        status = csr_status();
        if ( (status == CSR_ST_DONE) || (status == CSR_ST_ERROR) ) {
            return status;
        }
    }
    return CSR_TIMEOUT;
}
