/**
  Copyright (c) 2011-2012, ARM Limited. All rights reserved.
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/IoLib.h>
#include <Library/PlatformSecLib.h>
#include <Library/MemoryMapHelperLib.h>

#include "PlatformRegisters.h"

VOID
StopApWatchdog ()
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR ApWdtRegion;

  // Locate "AP Watchdog" Memory Region
  Status = LocateMemoryRegionByName ("AP Watchdog", &ApWdtRegion);
  if (EFI_ERROR (Status)) {
    return;
  }

  //stop wdt
  MmioWrite32 (ApWdtRegion.Address + WD0_LOCK, WD0_UNLOCK);
  MmioWrite32 (ApWdtRegion.Address + WD0_CONTROL, 0);
  MmioWrite32 (ApWdtRegion.Address + WD0_INTCLR, 1);
  MmioWrite32 (ApWdtRegion.Address + WD0_LOCK, 1);
  MmioRead32(ApWdtRegion.Address + WD0_LOCK); 
}

VOID
PlatformInitialize ()
{
   //Stop the AP watchdog
   StopApWatchdog ();
}
