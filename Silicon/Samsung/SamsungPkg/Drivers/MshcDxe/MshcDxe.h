/** @file
  Copyright (c) 2011, Samsung Electronics Co. All rights reserved.<BR>

  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
**/

#ifndef _MSHCDXE_H_
#define _MSHCDXE_H_

#include <Protocol/BlockIo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/DiskInfo.h>

#include <Library/MshcHostBridge.h>

#include "MshcHost.h"
#include "MshcDxe_CMD.h"

#define ACMD41_TIMEOUT_MS              (1000)

typedef enum {
  UNKNOWN_CARD,
  SD_CARD,
  SD_CARD_2,
  SD_CARD_2_HIGH,
  MMC_CARD
} CARD_TYPE;

//
// Extended CSD
//
#define EXT_CSD_SIZE                   (512)
#define EXT_CSD_BUS_WIDTH              (183)
#define EXT_CSD_HS_TIMING              (185)
#define EXT_CSD_REV                    (192)
#define EXT_CSD_SEC_CNT                (212)

#define EXT_CSD_BUS_WIDTH_1            (0)
#define EXT_CSD_BUS_WIDTH_4            (1)
#define EXT_CSD_BUS_WIDTH_8            (2)

#define EXT_CSD_HS_TIMING_LEGACY       (0)
#define EXT_CSD_HS_TIMING_HS           (1)

#define MMC_SWITCH_WRITE_BYTE          (3)
#define MMC_SWITCH_ARG(Index, Value) \
  (((UINT32)MMC_SWITCH_WRITE_BYTE << 24) | ((UINT32)(Index) << 16) | ((UINT32)(Value) << 8))


#define EXT_CSD_REV_SEC_CNT_VALID      (2)

#define MMC_OCR_SECTOR_MODE            (0x40000000)
#define MMC_OCR_VOLTAGE_WINDOW         (0x00FF8000)
#define MMC_OP_COND_TIMEOUT_MS         (1000)

typedef struct {
  UINT16    RCA;
  CARD_TYPE CardType;
  BOOLEAN   HighCapacity;
  BOOLEAN   SupportsUhs;
  BOOLEAN   BusAt1V8;

  //
  // Taken from the card's configuration register.
  //
  UINT8     SpecVersion;
  BOOLEAN   Supports4Bit;
  UINTN     BlockSize;
  UINTN     NumBlocks;
  UINT32    OCR;
  UINT32    CID[4];
  UINT32    CSD[4];
} CARD_INFO;

#pragma pack(1)
typedef struct {
  VENDOR_DEVICE_PATH        Mmc;
  EFI_DEVICE_PATH_PROTOCOL  End;
} MSHC_DEVICE_PATH;
#pragma pack()

#define MSHC_INSTANCE_SIGNATURE        SIGNATURE_32 ('m', 's', 'h', 'c')
#define MSHC_INSTANCE_FROM_BLOCKIO(a)  CR (a, MSHC_INSTANCE, BlockIo, MSHC_INSTANCE_SIGNATURE)
#define MSHC_INSTANCE_FROM_DISKINFO(a) CR (a, MSHC_INSTANCE, DiskInfo, MSHC_INSTANCE_SIGNATURE)

typedef struct {
  UINT32                Signature;
  MSHC_CONTROLLER       Controller;
  CARD_INFO             CardInfo;
  BOOLEAN               SkipUhs;
  EFI_HANDLE            Handle;
  EFI_BLOCK_IO_MEDIA    Media;
  EFI_BLOCK_IO_PROTOCOL BlockIo;
  EFI_DISK_INFO_PROTOCOL DiskInfo;
  MSHC_DEVICE_PATH      DevicePath;
} MSHC_INSTANCE;

EFI_STATUS
EFIAPI
MshcDiskInfoInquiry (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *InquiryData,
  IN OUT UINT32            *InquiryDataSize
  );

EFI_STATUS
EFIAPI
MshcDiskInfoIdentify (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *IdentifyData,
  IN OUT UINT32            *IdentifyDataSize
  );

EFI_STATUS
EFIAPI
MshcDiskInfoSenseData (
  IN EFI_DISK_INFO_PROTOCOL *This,
  IN OUT VOID              *SenseData,
  IN OUT UINT32            *SenseDataSize,
  OUT UINT8                *SenseDataNumber
  );

EFI_STATUS
EFIAPI
MshcDiskInfoWhichIde (
  IN EFI_DISK_INFO_PROTOCOL *This,
  OUT UINT32               *IdeChannel,
  OUT UINT32               *IdeDevice
  );

/**
  Works out how many Blocks the Card holds from its CSD.
**/
EFI_STATUS
MshcDecodeCsd (IN OUT MSHC_INSTANCE *Instance);

/**
  Brings an eMMC from Idle to Standby.

  @retval EFI_UNSUPPORTED       Nothing Answered, there is no eMMC here.
**/
EFI_STATUS
MshcMmcIdentify (IN OUT MSHC_INSTANCE *Instance);

/**
  Takes an Identified eMMC up to its Working Width and Speed.
**/
EFI_STATUS
MshcMmcConfigure (IN OUT MSHC_INSTANCE *Instance);

#endif /* _MSHCDXE_H_ */
