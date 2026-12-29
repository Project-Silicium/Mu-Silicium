/**
  Copyright (c) 2011 - 2012, ARM Limited. All rights reserved.
  Copyright (c) 2026, Project Silicium. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/IoLib.h>
#include <Library/PlatformSecLib.h>
#include <Library/MemoryMapHelperLib.h>

#include "PlatformRegisters.h"

VOID
StopApWatchdog (VOID)
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR ApWdtRegion;

  // Locate "AP Watchdog" Memory Region
  Status = LocateMemoryRegionByName ("AP Watchdog", &ApWdtRegion);
  if (EFI_ERROR (Status)) {
    return;
  }

  // Unlock Watchdog
  MmioWrite32 (ApWdtRegion.Address + WD0_LOCK, WD0_UNLOCK);

  // Reconfigure Watchdog
  MmioWrite32 (ApWdtRegion.Address + WD0_CONTROL, 0);
  MmioWrite32 (ApWdtRegion.Address + WD0_INTCLR,  1);
  MmioWrite32 (ApWdtRegion.Address + WD0_LOCK,    1);

  // Re-lock Watchdog
  MmioRead32  (ApWdtRegion.Address + WD0_LOCK); 
}

VOID
PlatformInitialize (VOID)
{
  // Stop AP Watchdog
  StopApWatchdog ();
}
