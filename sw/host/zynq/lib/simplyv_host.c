// Author: Federica Sarnataro
// Description: driver of Simply-V for the Zynq-7000 PS, see simplyv_host.h.

#include "simplyv_host.h"

uint32_t simplyv_get_status(void)
{
    return csr_status();
}

const char *simplyv_status_name(uint32_t status)
{
    switch (status) {
        case CSR_ST_IDLE:  return "IDLE";
        case CSR_ST_BUSY:  return "BUSY";
        case CSR_ST_DONE:  return "DONE";
        case CSR_ST_ERROR: return "ERROR";
        case CSR_ST_HALT:  return "HALT";
        case CSR_TIMEOUT:  return "TIMEOUT";
        default:           return "UNKNOWN";
    }
}

volatile uint32_t *simplyv_host_ptr(uint32_t cpu_addr)
{
    return (volatile uint32_t *)(uintptr_t)(PS_M_AXI_GP0_BASEADDR + cpu_addr);
}

void simplyv_reset_cpu(void)
{
    csr_reset_cpu();
}

void simplyv_reset_all(void)
{
    csr_reset_all();
}

uint32_t simplyv_load_program(uint32_t boot_addr, const uint32_t *image, uint32_t words)
{
    volatile uint32_t *dst = simplyv_host_ptr(boot_addr);
    uint32_t errors = 0;

    csr_load_program(boot_addr);
    // 32-bit writes, as the image
    for (uint32_t i = 0; i < words; i++) {
        dst[i] = image[i];
    }
    for (uint32_t i = 0; i < words; i++) {
        if (dst[i] != image[i]) {
            errors++;
        }
    }
    return errors;
}

void simplyv_load_input_data(uint32_t ptr_in, uint32_t ptr_out)
{
    csr_load_input_data(ptr_in, ptr_out);
}

void simplyv_run(void)
{
    csr_run();
}

uint32_t simplyv_wait(uint32_t max_polls)
{
    return csr_wait(max_polls);
}
