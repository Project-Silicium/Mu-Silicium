//
// Copyright (c) 2011 - 2025, Arm Limited. All rights reserved.
// Copyright (c) 2026, Project Silicium. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//

#include <AsmMacroLib.h>

#include <Library/ArmLib.h>

ASM_FUNC (_ModuleEntryPoint)
  // Do Platform Specific Initialization
  bl    ASM_PFX (PlatformAssemblyInitialize)

  // Disable Interrupts, CPU Caches & MMU
  bl    ASM_PFX (ArmDisableInterrupts)
  bl    ASM_PFX (ArmDisableCachesAndMmu)

  // Invalidate I-Cache & TLB
  bl    ASM_PFX (ArmInvalidateInstructionCache)
  bl    ASM_PFX (ArmInvalidateTlb)

  // Enable Floating Point
  bl    ASM_PFX (ArmEnableVFP)

  // Setup EL Exception Levels
  EL1_OR_EL2 (x0)
1:bl    ASM_PFX (SetupExceptionLevel1)
  b     ASM_PFX (SetupStackPointer)
2:bl    ASM_PFX (SetupExceptionLevel2)
  b     ASM_PFX (SetupStackPointer)

ASM_PFX (SetupStackPointer):
  // Set Stack Pointer to current EL
  msr   SPSel, #1
  isb

  // Get Stack Details
  MOV64 (x0, FixedPcdGet64 (PcdCPUCoresStackBase))
  MOV32 (x1, FixedPcdGet32 (PcdCPUCorePrimaryStackSize))

  // Set Stack Pointer
  add   x2, x0, x1
  mov   sp, x2

  // Clear Stack
  mov   x3, xzr
0:stp   x3, x3, [x0], #16
  cmp   x0, x2
  b.lt  0b

ASM_PFX (EnterSecEntry):
  // Re-Enable CPU Caches
  bl    ASM_PFX (ArmEnableInstructionCache)
  bl    ASM_PFX (ArmEnableDataCache)

  // Set Jump Location
  ldr   x0, =ASM_PFX (SecEntry)

  // Clear Frame Pointer
  mov   x29, xzr

  // Jump to C Code
  blr   x0

  // Infinite Loop
0:wfi
  b     0b
