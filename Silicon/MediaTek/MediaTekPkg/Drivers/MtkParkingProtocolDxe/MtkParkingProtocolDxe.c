/** @file
  MediaTek ACPI ARM Parking Protocol v1 workaround for GZ.

  GZ (the vendor EL2 hypervisor) intercepts PSCI CPU_ON and forces the guest
  context_id to zero.  Windows passes a per-CPU parking page physical address
  in x3 and its secondary entry expects x0 to carry that context.  With GZ
  active, x0 is zero on every secondary core.

  This driver runs only on the GZ path (CurrentEL == EL1): it reserves a
  position-independent parking stub plus 4KB mailbox/stack pages, starts every
  secondary CPU through GZ PSCI CPU_ON with a stub that never consumes x0,
  publishes ParkingProtocolVersion/ParkedAddress in MADT, and clears the
  FADT PSCI-compliant bit so Windows brings the parked CPUs up through ACPI
  Parking Protocol instead of the broken PSCI CPU_ON path.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Guid/Acpi.h>
#include <Guid/EventGroup.h>
#include <IndustryStandard/Acpi20.h>
#include <IndustryStandard/Acpi63.h>
#include <Library/ArmSmcLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#define MTK_PARKING_MAX_CPUS        8
#define MTK_PARKING_STUB_TABLE_OFF  0x100
#define MTK_PARKING_TABLE_ENTRY_SZ  32
#define MTK_PARKING_CPU_ON_AARCH64  0xC4000003ULL
#define MTK_PARKING_PSCI_SUCCESS    0ULL

#define MTK_PARKING_MARKER_READY    0x4D54504BULL /* "MTPK" */
#define MTK_PARKING_MARKER_SKIP     0x4D545053ULL /* "MTPS" */
#define MTK_PARKING_MARKER_FAIL     0x4D545046ULL /* "MTPF" */
#define MTK_PARKING_STUB_REACHED    0x53545542U   /* "STUB" in mailbox reserved */
#define MTK_PARKING_STUB_JUMPED     0x4A4D5054U   /* "JMPT" in mailbox reserved */

typedef struct {
  UINT64  Mpidr;
  UINT64  MailboxPa;
  UINT64  StackTop;
  UINT64  Reserved;
} MTK_PARKING_ENTRY;

STATIC CONST UINT8 mParkingStub[] = {
#include "MtkParkingStub.inc"
};

STATIC BOOLEAN mDone;

STATIC UINT32
ReadCurrentEl (
  VOID
  )
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, CurrentEL" : "=r" (Value));
  return (UINT32)((Value >> 2) & 3);
}

STATIC UINT64
ReadMpidrEl1 (
  VOID
  )
{
  UINT64  Value;

  __asm__ volatile ("mrs %0, mpidr_el1" : "=r" (Value));
  return Value;
}

STATIC VOID
UpdateAcpiChecksum (
  IN EFI_ACPI_DESCRIPTION_HEADER  *Header
  )
{
  UINT8  Sum;

  Header->Checksum = 0;
  Sum = CalculateSum8 ((UINT8 *)Header, Header->Length);
  Header->Checksum = (UINT8)(0 - Sum);
}

STATIC BOOLEAN
FindAcpiTables (
  OUT EFI_ACPI_DESCRIPTION_HEADER  **MadtOut,
  OUT EFI_ACPI_DESCRIPTION_HEADER  **FadtOut
  )
{
  EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *Xsdt;
  EFI_ACPI_DESCRIPTION_HEADER                   *Table;
  UINTN                                         Offset;
  BOOLEAN                                       HaveMadt;
  BOOLEAN                                       HaveFadt;

  *MadtOut = NULL;
  *FadtOut = NULL;
  if (EFI_ERROR (EfiGetSystemConfigurationTable (&gEfiAcpiTableGuid, (VOID **)&Rsdp)) ||
      (Rsdp == NULL) ||
      (Rsdp->Signature != EFI_ACPI_2_0_ROOT_SYSTEM_DESCRIPTION_POINTER_SIGNATURE) ||
      (Rsdp->Revision < 2) ||
      (Rsdp->Length != sizeof (*Rsdp)) ||
      (Rsdp->XsdtAddress == 0))
  {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: RSDP missing/unusable\n"));
    return FALSE;
  }

  Xsdt = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)Rsdp->XsdtAddress;
  if ((Xsdt->Signature != EFI_ACPI_2_0_EXTENDED_SYSTEM_DESCRIPTION_TABLE_SIGNATURE) ||
      (Xsdt->Length < sizeof (*Xsdt)) ||
      (Xsdt->Length > SIZE_1MB))
  {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: XSDT invalid\n"));
    return FALSE;
  }

  HaveMadt = FALSE;
  HaveFadt = FALSE;
  for (Offset = sizeof (*Xsdt); Offset + sizeof (UINT64) <= Xsdt->Length; Offset += sizeof (UINT64)) {
    Table = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)ReadUnaligned64 ((UINT64 *)((UINT8 *)Xsdt + Offset));
    if ((Table == NULL) || (Table->Length < sizeof (*Table)) || (Table->Length > SIZE_1MB)) {
      continue;
    }

    if (Table->Signature == EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_SIGNATURE) {
      *MadtOut = Table;
      HaveMadt = TRUE;
    } else if (Table->Signature == EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE_SIGNATURE) {
      *FadtOut = Table;
      HaveFadt = TRUE;
    }
  }

  return HaveMadt && HaveFadt;
}

STATIC EFI_STATUS
StartParkingCpus (
  IN EFI_ACPI_DESCRIPTION_HEADER  *Madt,
  IN EFI_ACPI_DESCRIPTION_HEADER  *FadtHeader
  )
{
  EFI_ACPI_6_3_GIC_STRUCTURE         *Giccs[MTK_PARKING_MAX_CPUS];
  EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE  *Fadt;
  UINT8                              *Ptr;
  UINT8                              *End;
  UINTN                              GiccCount;
  UINTN                              Index;
  UINTN                              Pages;
  EFI_PHYSICAL_ADDRESS               Base;
  EFI_PHYSICAL_ADDRESS               MaxAddress;
  EFI_PHYSICAL_ADDRESS               StubPage;
  UINT64                             CurrentMpidr;
  EFI_STATUS                         Status;
  MTK_PARKING_ENTRY                  *Entry;
  UINTN                              Started;
  UINTN                              Reached;
  UINTN                              Try;
  UINTN                              ApCount;
  UINTN                              Jumped;

  if (Madt->Length < sizeof (EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_HEADER)) {
    return EFI_INVALID_PARAMETER;
  }

  GiccCount = 0;
  Ptr = (UINT8 *)Madt + sizeof (EFI_ACPI_6_3_MULTIPLE_APIC_DESCRIPTION_TABLE_HEADER);
  End = (UINT8 *)Madt + Madt->Length;
  while (Ptr + 2 <= End) {
    UINT8  EntryType;
    UINT8  EntryLength;

    EntryType = Ptr[0];
    EntryLength = Ptr[1];
    if ((EntryLength < 2) || (Ptr + EntryLength > End)) {
      break;
    }

    if ((EntryType == EFI_ACPI_6_3_GIC) &&
        (EntryLength >= OFFSET_OF (EFI_ACPI_6_3_GIC_STRUCTURE, ParkedAddress) + sizeof (UINT64)))
    {
      EFI_ACPI_6_3_GIC_STRUCTURE  *Gicc = (EFI_ACPI_6_3_GIC_STRUCTURE *)Ptr;
      if ((Gicc->Flags & EFI_ACPI_6_3_GIC_ENABLED) != 0) {
        if (GiccCount >= MTK_PARKING_MAX_CPUS) {
          DEBUG ((DEBUG_ERROR, "MTK-PARK: too many GICC entries\n"));
          return EFI_UNSUPPORTED;
        }
        Giccs[GiccCount++] = Gicc;
      }
    }

    Ptr += EntryLength;
  }

  if (GiccCount < 2) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: only %u enabled GICC entries\n", (UINT32)GiccCount));
    return EFI_NOT_FOUND;
  }

  if (FadtHeader->Length < OFFSET_OF (EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE, ArmBootArch) + sizeof (UINT16)) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: FADT too short\n"));
    return EFI_INVALID_PARAMETER;
  }
  Fadt = (EFI_ACPI_6_3_FIXED_ACPI_DESCRIPTION_TABLE *)FadtHeader;

  Pages = 1 + GiccCount + GiccCount; /* stub page + one mailbox page + one stack page per CPU */
  MaxAddress = 0xFFFFFFFFULL;
  Base = MaxAddress;
  Status = gBS->AllocatePages (AllocateMaxAddress, EfiReservedMemoryType, Pages, &Base);
  if (EFI_ERROR (Status)) {
    Base = MaxAddress;
    Status = gBS->AllocatePages (AllocateMaxAddress, EfiRuntimeServicesData, Pages, &Base);
    if (!EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "MTK-PARK: reserved alloc failed, runtime fallback base=%lx\n", Base));
    }
  }
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: AllocatePages(%u) failed %r\n", (UINT32)Pages, Status));
    return Status;
  }

  ZeroMem ((VOID *)(UINTN)Base, Pages * EFI_PAGE_SIZE);
  StubPage = Base;
  CopyMem ((VOID *)(UINTN)StubPage, mParkingStub, sizeof (mParkingStub));

  for (Index = 0; Index < GiccCount; Index++) {
    UINT64  MailboxPa;
    UINT64  StackTop;
    volatile UINT32  *CpuId;
    volatile UINT64  *EntryPoint;

    Entry = (MTK_PARKING_ENTRY *)(UINTN)(StubPage + MTK_PARKING_STUB_TABLE_OFF +
                                         Index * MTK_PARKING_TABLE_ENTRY_SZ);
    MailboxPa = Base + EFI_PAGE_SIZE * (1 + Index);
    StackTop = Base + EFI_PAGE_SIZE * (1 + GiccCount + Index) + EFI_PAGE_SIZE;

    Entry->Mpidr = Giccs[Index]->MPIDR & 0xFFFFULL;
    Entry->MailboxPa = MailboxPa;
    Entry->StackTop = StackTop;
    Entry->Reserved = 0;

    CpuId = (volatile UINT32 *)(UINTN)MailboxPa;
    EntryPoint = (volatile UINT64 *)(UINTN)(MailboxPa + 8);
    *CpuId = 0xFFFFFFFFU;
    *EntryPoint = 0;

    Giccs[Index]->CPUInterfaceNumber = Giccs[Index]->AcpiProcessorUid;
    Giccs[Index]->ParkingProtocolVersion = 1;
    Giccs[Index]->ParkedAddress = MailboxPa;
  }

  /*
   * Keep FADT ArmBootArch PSCI_COMPLIANT set: on GICv3, Windows has no
   * StartProcessor callback and relies on the PSCI state machine to wait
   * for APs.  MediaTekErrataPatchesLib short-circuits HalpPowerPsciCpuOn
   * on the GZ (EL1) path so Windows writes the mailbox and waits cleanly.
   */
  (VOID)Fadt;
  UpdateAcpiChecksum (Madt);

  WriteBackDataCacheRange ((VOID *)(UINTN)Base, Pages * EFI_PAGE_SIZE);
  InvalidateInstructionCacheRange ((VOID *)(UINTN)StubPage, sizeof (mParkingStub));

  CurrentMpidr = ReadMpidrEl1 ();
  DEBUG ((DEBUG_ERROR, "MTK-PARK: EL1 GZ, %u GICCs, stub=%lx mailbox=%lx stack=%lx\n",
          (UINT32)GiccCount, StubPage, Base + EFI_PAGE_SIZE,
          Base + EFI_PAGE_SIZE * (1 + GiccCount)));

  ApCount = 0;
  for (Index = 0; Index < GiccCount; Index++) {
    ARM_SMC_ARGS  Args;
    UINTN         Ret;

    if ((Giccs[Index]->MPIDR & 0xFFFFULL) == (CurrentMpidr & 0xFFFFULL)) {
      continue;
    }

    ZeroMem (&Args, sizeof (Args));
    Args.Arg0 = MTK_PARKING_CPU_ON_AARCH64;
    Args.Arg1 = Giccs[Index]->MPIDR;
    Args.Arg2 = StubPage;
    Args.Arg3 = 0;
    ArmCallSmc (&Args);
    Ret = Args.Arg0;
    DEBUG ((DEBUG_ERROR, "MTK-PARK: CPU uid=%u mpidr=%lx cpu_on=%lx mailbox=%lx\n",
            Giccs[Index]->AcpiProcessorUid, Giccs[Index]->MPIDR, Ret,
            Giccs[Index]->ParkedAddress));
    if (Ret == MTK_PARKING_PSCI_SUCCESS) {
      ApCount++;
    } else {
      DEBUG ((DEBUG_ERROR, "MTK-PARK: CPU_ON failed for uid=%u byte=%02x\n",
              Giccs[Index]->AcpiProcessorUid, (UINT8)Giccs[Index]->AcpiProcessorUid));
    }
  }

  /* Give the parked cores time to reach our stub and log whether they did. */
  Reached = 0;
  Jumped = 0;
  for (Try = 0; Try < 50; Try++) {
    Reached = 0;
    Jumped = 0;
    for (Index = 0; Index < GiccCount; Index++) {
      if ((Giccs[Index]->MPIDR & 0xFFFFULL) == (CurrentMpidr & 0xFFFFULL)) {
        continue;
      }
      WriteBackInvalidateDataCacheRange ((VOID *)(UINTN)Giccs[Index]->ParkedAddress, EFI_PAGE_SIZE);
      Started = *(volatile UINT32 *)(UINTN)(Giccs[Index]->ParkedAddress + 4);
      if (Started == MTK_PARKING_STUB_REACHED) {
        Reached++;
      } else if (Started == MTK_PARKING_STUB_JUMPED) {
        Jumped++;
      }
    }
    if (Reached == ApCount) {
      break;
    }
    gBS->Stall (10000); /* 10 ms */
  }
  DEBUG ((DEBUG_ERROR, "MTK-PARK: stub reached=%u/%u jumped=%u\n",
          (UINT32)(Reached + Jumped), (UINT32)ApCount, (UINT32)Jumped));

  return EFI_SUCCESS;
}

STATIC VOID EFIAPI
OnReadyToBoot (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
  EFI_ACPI_DESCRIPTION_HEADER  *Madt;
  EFI_ACPI_DESCRIPTION_HEADER  *Fadt;
  EFI_STATUS                   Status;

  (VOID)Event;
  (VOID)Context;

  if (mDone) {
    return;
  }

  if (ReadCurrentEl () != 1) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: CurrentEL=%u, GZ path not active, skip\n", ReadCurrentEl ()));
    mDone = TRUE;
    return;
  }

  if (!FindAcpiTables (&Madt, &Fadt)) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: ACPI MADT/FADT not found\n"));
    return;
  }

  Status = StartParkingCpus (Madt, Fadt);
  DEBUG ((DEBUG_ERROR, "MTK-PARK: ready=%r\n", Status));
  mDone = TRUE;
}

EFI_STATUS
EFIAPI
MtkParkingProtocolDxeInitialize (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_EVENT  Event;
  EFI_STATUS  Status;

  (VOID)ImageHandle;
  (VOID)SystemTable;

  Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  OnReadyToBoot,
                  NULL,
                  &gEfiEventReadyToBootGuid,
                  &Event
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "MTK-PARK: CreateEventEx failed %r\n", Status));
    return Status;
  }

  DEBUG ((DEBUG_ERROR, "MTK-PARK: driver loaded, EL=%u\n", ReadCurrentEl ()));
  return EFI_SUCCESS;
}
