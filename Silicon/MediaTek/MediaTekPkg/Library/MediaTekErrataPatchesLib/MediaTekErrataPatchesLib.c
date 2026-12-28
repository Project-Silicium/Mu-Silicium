/** @file
  MediaTek ErrataPatchesLib for GZ (EL1) SMP workaround.

  On MediaTek SoCs with GZ active (CurrentEL == EL1), GZ intercepts PSCI
  CPU_ON and zeroes context_id / x0..x6.  MtkParkingProtocolDxe pre-starts
  secondary CPUs into a parking stub; this library injects a small shellcode
  at winload TransferToKernel that patches ntoskrnl!HalpPowerPsciCpuOn to
  return 0 so Windows writes the mailbox and waits for the parked CPUs.

  On noGZ boots (CurrentEL == EL2), no shellcode is injected.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/ErrataPatchesLib.h>

STATIC UINT8 mTransferShellCode[] = {
#include "ShellCode.inc"
};

STATIC UINT32
ReadCurrentEl (
  VOID
  )
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, CurrentEL" : "=r" (Value));
  return (UINT32)((Value >> 2) & 3);
}

VOID
ApplyPlatformErrataPatches (
  IN EFI_PHYSICAL_ADDRESS  Base,
  IN EFI_PHYSICAL_ADDRESS  End
  )
{
  (VOID)Base;
  (VOID)End;
}

VOID
GetPlatformShellCode (
  OUT UINT8  **ShellCode,
  OUT UINTN   *ShellCodeSize
  )
{
  if (ReadCurrentEl () != 1) {
    DEBUG ((DEBUG_ERROR, "MTK-ERRATA: CurrentEL=%u, skip HalpPowerPsciCpuOn patch\n", ReadCurrentEl ()));
    *ShellCode     = NULL;
    *ShellCodeSize = 0;
    return;
  }

  DEBUG ((DEBUG_ERROR, "MTK-ERRATA: EL1 GZ active, injecting HalpPowerPsciCpuOn patch (%u bytes)\n", (UINT32)sizeof (mTransferShellCode)));
  *ShellCode     = mTransferShellCode;
  *ShellCodeSize = sizeof (mTransferShellCode);
}
