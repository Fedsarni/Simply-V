// PS side of the CSR test UC4 (Zynq profile, point 4): illegal command.
// After the power-on Simply-V is in BUSY. The Cortex-A9 #0 sends LOAD PROGRAM, which is legal
// only in IDLE: the CSR must answer with STATUS = ERROR. The recovery from ERROR is UC5.
// There is no CPU program: the CPU only has to be running (BUSY), as after the power-on.
// All the combinations of state and command are tested in simulation (tb_csr_fsm).
#include <stddef.h>
#include <stdint.h>
#include "xil_printf.h"
#include "simplyv_host.h"

int main(void)
{
    uint32_t status;

    // Precondition: BUSY, as after the power-on
    status = simplyv_get_status();
    xil_printf("[PS] CSR at 0x%08x, STATUS %s\r\n", (uint32_t)CSR_HOST_BASEADDR, simplyv_status_name(status));
    if (status != CSR_ST_BUSY) {
        xil_printf("[PS] ERROR: expected BUSY\r\n");
        return 1;
    }

    // Illegal command: LOAD PROGRAM in BUSY
    (void)simplyv_load_program((uint32_t)_peripheral_BRAM_0_start, NULL, 0);
    status = simplyv_get_status();
    xil_printf("[PS] LOAD PROGRAM in BUSY (illegal) -> STATUS %s\r\n", simplyv_status_name(status));
    if (status != CSR_ST_ERROR) {
        xil_printf("[PS] ERROR: expected ERROR\r\n");
        return 1;
    }

    xil_printf("[PS] Test passed\r\n");
    return 0;
}
