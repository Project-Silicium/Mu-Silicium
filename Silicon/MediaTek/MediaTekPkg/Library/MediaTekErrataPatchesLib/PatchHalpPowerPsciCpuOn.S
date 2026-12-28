// SPDX-License-Identifier: BSD-2-Clause-Patent
//
// Winload TransferToKernel shellcode for MediaTek GZ (EL1) SMP workaround.
//
// Injected by KernelErrataPatcherLib into winload.efi's .text cave.  The last
// 8 bytes of this blob are overwritten at runtime with the original
// TransferToKernel physical/virtual address.
//
// Scans modules in LoaderBlock->LoadOrderListHead (offset 0x10) for the unique
// signature inside ntoskrnl!HalpPowerPsciCpuOn and patches the function body
// (keeping pacibsp at +0x00) to return STATUS_SUCCESS (0):
//   +0x04: mov w0, #0
//   +0x08: ret
//
// On GZ-active boots (EL1), MtkParkingProtocolDxe has already started all
// secondary CPUs through GZ into a parking stub that waits for Windows to
// populate the per-CPU mailbox (context, VA, entry point, dsb sy, cpu_id).
// Returning 0 from HalpPowerPsciCpuOn lets Windows stay on its native PSCI
// wait path instead of crashing on GICv3's NULL StartProcessor callback.

    .section .text
    .global MtkPatchHalpPowerPsciCpuOn
    .type MtkPatchHalpPowerPsciCpuOn, %function
MtkPatchHalpPowerPsciCpuOn:
    stp     x0, x1, [sp, #-0x10]!
    stp     x2, x3, [sp, #-0x10]!
    stp     x4, x5, [sp, #-0x10]!
    stp     x6, x7, [sp, #-0x10]!
    stp     x8, x9, [sp, #-0x10]!
    stp     x10, x11, [sp, #-0x10]!
    stp     x12, x13, [sp, #-0x10]!

    mov     x10, x0
    add     x10, x10, #0x10       // &LoaderBlock->LoadOrderListHead
    ldr     x7, [x10]             // first KLDR_DATA_TABLE_ENTRY
    cmp     x7, x10
    b.eq    .Ldone

    // Signature at HalpPowerPsciCpuOn + 0x14:
    //   +0x00: ldr  w8, [x9, #0x60]  (0xb9406128)
    //   +0x04: mov  x3, x2           (0xaa0203e3)
    //   +0x08: tbnz w8, #0, +0xc     (0x37000068)
    //   +0x14: ldr  x2, [x1]         (0xf9400022)
    //   +0x18: mov  x1, x0           (0xaa0003e1)
    //   +0x1c: mov  x0, x9           (0xaa0903e0)
    movz    x6, #0x6128
    movk    x6, #0xb940, lsl #16
    movk    x6, #0x03e3, lsl #32
    movk    x6, #0xaa02, lsl #48

    movz    w8, #0x0068
    movk    w8, #0x3700, lsl #16

    movz    x11, #0x0022
    movk    x11, #0xf940, lsl #16
    movk    x11, #0x03e1, lsl #32
    movk    x11, #0xaa00, lsl #48

    movz    w12, #0x03e0
    movk    w12, #0xaa09, lsl #16

.Lnext_mod:
    ldr     x5, [x7, #0x30]       // DllBase
    ldr     w4, [x7, #0x40]       // SizeOfImage
    cbz     x5, .Ladvance_mod
    cmp     w4, #0x40
    b.lo    .Ladvance_mod
    add     x4, x5, x4
    sub     x4, x4, #0x20         // safe scan limit

.Lscan:
    cmp     x5, x4
    b.hs    .Ladvance_mod
    ldr     x2, [x5]
    cmp     x2, x6
    b.ne    .Lstep
    ldr     w2, [x5, #0x08]
    cmp     w2, w8
    b.ne    .Lstep
    ldr     x2, [x5, #0x14]
    cmp     x2, x11
    b.ne    .Lstep
    ldr     w2, [x5, #0x1c]
    cmp     w2, w12
    b.ne    .Lstep

    // Match found! Keep pacibsp at [x5 - 0x14], patch [x5 - 0x10]:
    //   mov w0, #0  (0x52800000)
    //   ret         (0xd65f03c0)
    sub     x2, x5, #0x10
    movz    w3, #0x0000
    movk    w3, #0x5280, lsl #16
    str     w3, [x2]
    movz    w3, #0x03c0
    movk    w3, #0xd65f, lsl #16
    str     w3, [x2, #4]

    dc      cvau, x2
    add     x3, x2, #4
    dc      cvau, x3
    dsb     ish
    ic      ivau, x2
    ic      ivau, x3
    dsb     ish
    isb
    b       .Ldone

.Lstep:
    add     x5, x5, #4
    b       .Lscan

.Ladvance_mod:
    ldr     x7, [x7]
    cmp     x7, x10
    b.ne    .Lnext_mod

.Ldone:
    ldp     x12, x13, [sp], #0x10
    ldp     x10, x11, [sp], #0x10
    ldp     x8, x9, [sp], #0x10
    ldp     x6, x7, [sp], #0x10
    ldp     x4, x5, [sp], #0x10
    ldp     x2, x3, [sp], #0x10
    ldp     x0, x1, [sp], #0x10

    ldr     x16, .Ltarget
    br      x16

    .balign 8
.Ltarget:
    .quad   0
    .size   MtkPatchHalpPowerPsciCpuOn, . - MtkPatchHalpPowerPsciCpuOn
