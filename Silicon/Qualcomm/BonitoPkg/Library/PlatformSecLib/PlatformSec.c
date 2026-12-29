/**
  Copyright (c) 2011 - 2012, ARM Limited. All rights reserved.
  Copyright (c) 2026, Project Silicium. All rights reserved.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Library/PlatformSecLib.h>
#include <Library/ArmSmmuDetachLib.h>

VOID
PlatformInitialize (VOID)
{
  // Set MDP SIDs
  CONST UINT16 MdpStreams[] = { 0x800, 0x801, 0x804 };

  // Detach IOMMU Domains
  ArmSmmuDetach (MdpStreams, ARRAY_SIZE (MdpStreams));
}
