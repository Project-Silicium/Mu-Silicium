//
// Copyright (c) 2011 - 2017, ARM Limited. All rights reserved.
// Copyright (c) 2026, Project Silicium. All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause-Patent
//

#include <AsmMacroLib.h>

#include <AArch64/AArch64.h>

//
// SCTRL_EL1 Bits
//
.set CTRL_XN_BIT,   BIT19
.set CTRL_SPAN_BIT, BIT23

//
// HCR_EL2 Bits
//
.set HCR_FIQ_BIT,    BIT3
.set HCR_IRQ_BIT,    BIT4
.set HCR_SERROR_BIT, BIT5

ASM_FUNC (SetupExceptionLevel1)
  // Re-Configure Access Control
  mov   x0, #CPACR_DEFAULT
  msr   cpacr_el1, x0

  // Disable SPAN & XN
  mrs   x0, sctlr_el1
  bic   x0, x0, #CTRL_XN_BIT
  orr   x0, x0, #CTRL_SPAN_BIT
  msr   sctlr_el1, x0

  // Synchronize Context
  isb

  ret

ASM_FUNC (SetupExceptionLevel2)
  // Clear SCTLR_EL2
  msr   sctlr_el2, xzr

  // Get current HCR_EL2 Configuration
  mrs   x0, hcr_el2

  // Redirect Interrupts to EL2
  orr   x0, x0, #HCR_FIQ_BIT
  orr   x0, x0, #HCR_IRQ_BIT
  orr   x0, x0, #HCR_SERROR_BIT

  // Write new HCR_EL2 Configuration
  msr   hcr_el2, x0

  // Setup EL1 Exceptions
  tst   x0, #ARM_HCR_E2H
  b.ne  SetupExceptionLevel1

  // Enable Architectural Features
  mov   x0, #AARCH64_CPTR_DEFAULT
  msr   cptr_el2, x0

  // Synchronize Context
  isb

  ret

ASM_FUNCTION_REMOVE_IF_UNREFERENCED
