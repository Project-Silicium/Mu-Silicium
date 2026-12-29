//
// Copyright (c) 2012 - 2013, ARM Limited. All rights reserved.
// Copyright (c) 2026, Project Silicium. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//

#include <AsmMacroLib.h>

//
// HCR_EL2 Bits
//
.set HCR_RW_BIT, BIT31

ASM_FUNC (DropExceptionLevel)
  // Set EL1 Execution State
  mov   x0, #HCR_RW_BIT
  msr   hcr_el2, x0

  // Set EL1 Entry Config
  mov   x0, #0x3C5
  msr   spsr_el2, x0

  // Set EL1 Entry Point
  msr   elr_el2, x30

  // Synchronize Context
  isb

  // Drop to EL1
  eret

ASM_FUNC (PlatformAssemblyInitialize)
  // Check Current Exception Level
  EL1_OR_EL2 (x0)
1:ret
2:b     ASM_PFX (DropExceptionLevel)
