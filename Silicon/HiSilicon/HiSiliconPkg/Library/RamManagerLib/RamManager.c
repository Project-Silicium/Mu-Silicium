#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/RamManagerLib.h>
#include <Library/IoLib.h>

#include "RamManager.h"

//
// Global Variables
//
STATIC EFI_PHYSICAL_ADDRESS MemoryStart;
STATIC EFI_PHYSICAL_ADDRESS MemoryEnd;
STATIC UINT64               MemorySize;
STATIC EFI_MEMORY_RANGE     HoleRange[3];

EFI_STATUS
GetUsableMemoryRanges (
  OUT EFI_MEMORY_RANGE **Range,
  OUT UINT8             *RangeCount)
{
  // Set Inital Values
  EFI_PHYSICAL_ADDRESS  CurrentMemoryStart = MemoryStart;
  EFI_MEMORY_RANGE     *LocalRange         = NULL;
  UINT8                 LocalRangeCount    = ARRAY_SIZE (HoleRange) + 1;

  // Allocate Memory
  LocalRange = AllocateZeroPool (sizeof (EFI_MEMORY_RANGE) * LocalRangeCount);
  if (LocalRange == NULL) {
    DEBUG ((EFI_D_ERROR, "Failed to Allocate Memory for Memory Ranges!\n"));
    return EFI_OUT_OF_RESOURCES;
  }

  // Go thru each Memory Hole
  for (UINT8 i = 0; i < ARRAY_SIZE (HoleRange); i++) {
    // Verify Memory Hole
    if (!HoleRange[i].Address) {
      continue;
    }

    // Set Memory Range Length
    UINT64 MemoryRangeLength = HoleRange[i].Address - CurrentMemoryStart;

    // Parse Memory Range
    if (MemoryRangeLength > 0) {
      LocalRange[i].Address = CurrentMemoryStart;
      LocalRange[i].Length  = MemoryRangeLength;
    }

    // Set new Memory Range Start
    CurrentMemoryStart = HoleRange[i].Address + HoleRange[i].Length;
  }
  
  // Add Remaining Memory
  if (MemoryEnd > CurrentMemoryStart) {
    LocalRange[LocalRangeCount - 1].Address = CurrentMemoryStart;
    LocalRange[LocalRangeCount - 1].Length  = MemoryEnd - CurrentMemoryStart;
  }

  // Pass Data
  *Range      = LocalRange;
  *RangeCount = LocalRangeCount;

  return EFI_SUCCESS;
}

EFI_STATUS
GetMemorySpace ()
{
  EFI_STATUS                   Status;
  EFI_MEMORY_REGION_DESCRIPTOR SctrlRegion;

  //Locate "SCTRL" Memory Region
  Status = LocateMemoryRegionByName ("SCTRL", &SctrlRegion);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Locate \"SCTRL\" Memory Region!\n"));
    return Status;
  }
  
  //Set Memory Address
  MemoryStart = FixedPcdGet64 (PcdSystemMemoryBase);

  //Get Memory Size via SCTRL 
  MemorySize = ((UINT64)((MmioRead32 (SctrlRegion.Address + 0x428) >> 8) & 0xFF)) << 30;

  return EFI_SUCCESS;
}

STATIC
UINT64
NearestPowerOfTwo (
  IN UINT64 Value
  )
{
  UINT64 Pow = 1ULL;
  while (Pow < Value) {
	Pow <<= 1;
  }
  return Pow;
}

STATIC
VOID
AddHole (
  IN OUT UINT8  *Count,
  IN     UINT64  Start,
  IN     UINT64  End
  )
{
	// Merge with previous hole if adjacent/overlapping
	if (*Count > 0) {
		EFI_MEMORY_RANGE *Prev = &HoleRange[*Count - 1];
		UINT64            PrevEnd = Prev->Address + Prev->Length;
		if (Start <= PrevEnd) {
			if (End > PrevEnd) {
				Prev->Length = End - Prev->Address;
			}
			return;
		}
	}

	HoleRange[*Count].Address = Start;
	HoleRange[*Count].Length  = End - Start;
	(*Count)++;
}
	
EFI_STATUS
GetMemoryHoles ()
{
	UINT64  RankSize;
	UINT64  Rank1Base;
	UINT64  Rank1End;
	BOOLEAN HasMmioRemap;
	UINT8   HoleCount = 0;

	// Clear Memory Hole Structure
	ZeroMem ((VOID *)HoleRange, sizeof (EFI_MEMORY_RANGE) * ARRAY_SIZE (HoleRange));
  
	RankSize = MemorySize / 2;
	Rank1Base = NearestPowerOfTwo(RankSize); //2G = 0x40000000, 3/4G = 0x80000000, 6/8G = 0x100000000, 12G = 0x200000000
	Rank1End = Rank1Base + RankSize;
	HasMmioRemap = (RankSize > MMIO_HOLE_START) || ((Rank1Base < MMIO_HOLE_START) && (Rank1End > MMIO_HOLE_START));
	MemoryEnd = (HasMmioRemap && (Rank1End < MMIO_REMAP_END)) ? MMIO_REMAP_END : Rank1End;

    // Gap between ranks below MMIO
    if ((RankSize < MMIO_HOLE_START) && (RankSize < Rank1Base)) {
        AddHole (&HoleCount, RankSize, Rank1Base);
    }

    // MMIO hole
    if (HasMmioRemap) {
        AddHole (&HoleCount, MMIO_HOLE_START, MMIO_HOLE_END);
    }

    // Gap between ranks above MMIO
    if ((RankSize >= MMIO_HOLE_END) && (RankSize < Rank1Base)) {
        AddHole (&HoleCount, RankSize, Rank1Base);
    }

    // Gap between rank 1 and 512 MB remap
    if (HasMmioRemap && (Rank1End < MMIO_REMAP_BASE)) {
        AddHole (&HoleCount, Rank1End, MMIO_REMAP_BASE);
    }

    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
GetMemoryData (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;

  // Get Memory Start & End
  Status = GetMemorySpace ();
  if (EFI_ERROR (Status)) {
    return Status;
  }
  
  // Get Memory Holes
  Status = GetMemoryHoles ();
  if (EFI_ERROR (Status)) {
    return Status;
  }
  
  return EFI_SUCCESS;
}

