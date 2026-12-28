// SPDX-License-Identifier: BSD-2-Clause-Patent
//
// ACPI ARM Parking Protocol v1 parking stub for MediaTek SoCs with GZ active.
// GZ's PSCI CPU_ON clears x0..x6 before entering EL1, so this stub must not
// consume any register context.  It identifies its CPU from MPIDR_EL1, finds
// its reserved mailbox page in the PC-relative table at offset 0x100, polls
// the mailbox entry_point field and branches there with the ACPI ARM MMU-off
// state.  The mailbox layout is the standard one:
//   0x00 u32 cpu_id      (firmware initialises to 0xFFFFFFFF)
//   0x04 u32 reserved    (zero)
//   0x08 u64 entry_point (firmware initialises to 0, clears before branch)
//
// Table entries are patched by MtkParkingProtocolDxe at runtime:
//   0x00 u64 normalised MPIDR (low 16 bits)
//   0x08 u64 mailbox physical address
//   0x10 u64 per-CPU stack top
//   0x18 u64 reserved

    .section .text
    .global MtkParkingStub
    .type MtkParkingStub, %function
MtkParkingStub:
    mrs     x0, mpidr_el1
    and     x1, x0, #0xffff
    adr     x3, MtkParkingStubTable
    mov     w4, #8
1:
    ldr     x5, [x3]
    cmp     x1, x5
    b.eq    2f
    add     x3, x3, #32
    subs    w4, w4, #1
    b.ne    1b
3:
    wfe
    b       3b
2:
    ldr     x6, [x3, #16]
    mov     sp, x6
    ldr     x7, [x3, #8]
    // Diagnostic marker in the ACPI mailbox reserved word (offset 4).
    movz    w10, #0x5542
    movk    w10, #0x5354, lsl #16
    str     w10, [x7, #4]
    add     x8, x7, #8
4:
    // Windows HalpInterruptSetProcessorStartContext writes page+0x20 context,
    // page+0x10 VA, page+0x08 entry point, dsb sy, and finally page+0x00 cpu_id.
    // Wait for cpu_id to transition away from 0xFFFFFFFF before reading entry_point.
    ldr     w11, [x7]
    cmn     w11, #1
    b.eq    4b
    dmb     ishld
    ldr     x9, [x8]
    cbz     x9, 4b
    movz    w10, #0x5054
    movk    w10, #0x4a4d, lsl #16
    str     w10, [x7, #4]
    str     xzr, [x8]
    dsb     sy
    // Preserve the PSCI-style context contract: x0 = parking page physical
    // address and x1..x6 zero.  The entry point is a physical address.
    mov     x0, x7
    mov     x1, xzr
    mov     x2, xzr
    mov     x3, xzr
    mov     x4, xzr
    mov     x5, xzr
    mov     x6, xzr
    br      x9
    .balign 16
    .org    0x100
MtkParkingStubTable:
    .space  32 * 8
    .size   MtkParkingStub, . - MtkParkingStub
