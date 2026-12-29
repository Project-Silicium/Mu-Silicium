#include <Library/DebugLib.h>
#include <Library/FrameBufferBltLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/BaseMemoryLib.h>

#include <Configuration/BootDevices.h>

#include "SimpleFb.h"

//
// Global Variables
//
STATIC FRAME_BUFFER_CONFIGURE       *mFbConfig = NULL;
STATIC EFI_MEMORY_REGION_DESCRIPTOR  mFbRegion = {0};

EFI_STATUS
EFIAPI
FbQueryMode (
  IN  EFI_GRAPHICS_OUTPUT_PROTOCOL          *This,
  IN  UINT32                                 ModeNumber,
  OUT UINTN                                 *SizeOfInfo,
  OUT EFI_GRAPHICS_OUTPUT_MODE_INFORMATION **Info)
{
  EFI_STATUS Status;

  // Verify Parameters
  if (This == NULL || Info == NULL || SizeOfInfo == NULL || ModeNumber != 0) {
    return EFI_INVALID_PARAMETER;
  }

  // Allocate Memory
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof (EFI_GRAPHICS_OUTPUT_MODE_INFORMATION), (VOID **)Info);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  // Pass Info Size
  *SizeOfInfo = sizeof (EFI_GRAPHICS_OUTPUT_MODE_INFORMATION);

  // Pass Frame Buffer Infos
  (*Info)->Version              = This->Mode->Info->Version;
  (*Info)->HorizontalResolution = This->Mode->Info->HorizontalResolution;
  (*Info)->VerticalResolution   = This->Mode->Info->VerticalResolution;
  (*Info)->PixelFormat          = This->Mode->Info->PixelFormat;
  (*Info)->PixelsPerScanLine    = This->Mode->Info->PixelsPerScanLine;

  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
FbSetMode (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL *This,
  IN UINT32                        ModeNumber)
{
  // Verify Mode Number
  return ModeNumber == 0 ? EFI_SUCCESS : EFI_UNSUPPORTED;
}

EFI_STATUS
EFIAPI
FbGopBlt (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL      *This,
  IN EFI_GRAPHICS_OUTPUT_BLT_PIXEL     *BltBuffer,
  IN EFI_GRAPHICS_OUTPUT_BLT_OPERATION  BltOperation,
  IN UINTN                              SourceX,
  IN UINTN                              SourceY,
  IN UINTN                              DestinationX,
  IN UINTN                              DestinationY,
  IN UINTN                              Width,
  IN UINTN                              Height,
  IN UINTN                              Delta)
{
  EFI_STATUS Status;
  EFI_TPL    Tpl;

  // Raise TPL Level
  Tpl = gBS->RaiseTPL (TPL_NOTIFY);

  // Draw to Frame Buffer
  Status = FrameBufferBlt (mFbConfig, BltBuffer, BltOperation, SourceX, SourceY, DestinationX, DestinationY, Width, Height, Delta);

  // Restore TPL Level
  gBS->RestoreTPL (Tpl);

  return Status;
}

STATIC EFI_GRAPHICS_OUTPUT_PROTOCOL mFrameBuffer = {
  FbQueryMode,
  FbSetMode,
  FbGopBlt,
  NULL
};

STATIC
EFI_STATUS
AllocateGopMemory (VOID)
{
  EFI_STATUS Status;

  // Allocate Memory
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof (EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE), (VOID *)&mFrameBuffer.Mode);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Allocate Memory for GOP Mode!\n"));
    return Status;
  }

  // Clear Memory
  ZeroMem ((VOID *)mFrameBuffer.Mode, sizeof (EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE));

  // Allocate Memory
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof (EFI_GRAPHICS_OUTPUT_MODE_INFORMATION), (VOID *)&mFrameBuffer.Mode->Info);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Allocate Memory for GOP Mode Info!\n"));
    return Status;
  }

  // Clear Memory
  ZeroMem ((VOID *)mFrameBuffer.Mode->Info, sizeof (EFI_GRAPHICS_OUTPUT_MODE_INFORMATION));

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
SetModeDetails (VOID)
{
  // Set Info Size
  mFrameBuffer.Mode->SizeOfInfo = sizeof (EFI_GRAPHICS_OUTPUT_MODE_INFORMATION);

  // Set Mode Infos
  mFrameBuffer.Mode->MaxMode = 1;
  mFrameBuffer.Mode->Mode    = 0;

  // Set Frame Buffer Range
  mFrameBuffer.Mode->FrameBufferBase = mFbRegion.Address;
  mFrameBuffer.Mode->FrameBufferSize = FB_WIDTH * FB_HEIGHT * FB_BPP;

  // Set Frame Buffer Infos
  mFrameBuffer.Mode->Info->Version              = 0;
  mFrameBuffer.Mode->Info->HorizontalResolution = FB_WIDTH;
  mFrameBuffer.Mode->Info->VerticalResolution   = FB_HEIGHT;
  mFrameBuffer.Mode->Info->PixelsPerScanLine    = FB_WIDTH;

  // Set Pixel Format
  switch (FB_COLOR_DEPTH) {
    case 32:
      mFrameBuffer.Mode->Info->PixelFormat = PixelBlueGreenRedReserved8BitPerColor;
      break;

    case 24:
      mFrameBuffer.Mode->Info->PixelFormat                   = PixelBitMask;
      mFrameBuffer.Mode->Info->PixelInformation.RedMask      = 0x00FF0000;
      mFrameBuffer.Mode->Info->PixelInformation.GreenMask    = 0x0000FF00;
      mFrameBuffer.Mode->Info->PixelInformation.BlueMask     = 0x000000FF;
      mFrameBuffer.Mode->Info->PixelInformation.ReservedMask = 0x00000000;
      break;

    case 16:
      mFrameBuffer.Mode->Info->PixelFormat                   = PixelBitMask;
      mFrameBuffer.Mode->Info->PixelInformation.RedMask      = 0x0000F800;
      mFrameBuffer.Mode->Info->PixelInformation.GreenMask    = 0x000007E0;
      mFrameBuffer.Mode->Info->PixelInformation.BlueMask     = 0x0000001F;
      mFrameBuffer.Mode->Info->PixelInformation.ReservedMask = 0x00000000;
      break;

    default:
      DEBUG ((EFI_D_ERROR, "Color Depth %u is not Supported!\n", FB_COLOR_DEPTH));
      return EFI_UNSUPPORTED;
  }

  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
CreateConfig (VOID)
{
  EFI_STATUS Status       = EFI_SUCCESS;
  UINTN      FbConfigSize = 0;

  // Create FrameBufferBltLib Configuration
  Status = FrameBufferBltConfigure ((VOID *)(UINTN)mFbRegion.Address, mFrameBuffer.Mode->Info, mFbConfig, &FbConfigSize);
  if (Status == EFI_BUFFER_TOO_SMALL && FbConfigSize != 0) {
    // Allocate Memory
    mFbConfig = AllocateZeroPool (FbConfigSize);
    if (mFbConfig == NULL) {
      DEBUG ((EFI_D_ERROR, "Failed to Allocate FrameBufferBltLib Configuration Memory!\n"));
      return EFI_OUT_OF_RESOURCES;
    }

    // Create FrameBufferBltLib Configuration
    Status = FrameBufferBltConfigure ((VOID *)(UINTN)mFbRegion.Address, mFrameBuffer.Mode->Info, mFbConfig, &FbConfigSize);
  }

  // Check for Errors
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Create FrameBufferBltLib Configuration!\n"));
  }

  return Status;
}

VOID
FreeMemoryBuffers (VOID)
{
  // Free GOP Buffers
  if (mFrameBuffer.Mode != NULL) {
    // Free Mode Info Buffer
    if (mFrameBuffer.Mode->Info != NULL) {
      gBS->FreePool (mFrameBuffer.Mode->Info);
    }

    // Free Mode Buffer
    gBS->FreePool (mFrameBuffer.Mode);
  }

  // Free Config Buffer
  if (mFbConfig != NULL) {
    FreePool (mFbConfig);
  }
}

EFI_STATUS
EFIAPI
SimpleFbEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;

  // Locate Frame Buffer Memory Region
  Status = LocateMemoryRegionByName ("Display Reserved", &mFbRegion);
  if (EFI_ERROR (Status)) {
    Status = LocateMemoryRegionByName ("Display_Reserved", &mFbRegion);
    if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "Failed to Locate Frame Buffer Memory Region!\n"));
      return Status;
    }
  }

  // Verify Frame Buffer Resolution
  if (FB_WIDTH < 640 || FB_HEIGHT < 475) {
    DEBUG ((EFI_D_ERROR, "The Frame Buffer Resolution is too Small!\n"));
    DEBUG ((EFI_D_ERROR, "Minimal Supported Resolution is: 640x475\n"));

    return EFI_UNSUPPORTED;
  }

  // Allocate GOP Memory
  Status = AllocateGopMemory ();
  if (EFI_ERROR (Status)) {
    goto cleanup;
  }

  // Set Frame Buffer Mode Details
  Status = SetModeDetails ();
  if (EFI_ERROR (Status)) {
    goto cleanup;
  }

  // Create Frame Buffer Config
  Status = CreateConfig ();
  if (EFI_ERROR (Status)) {
    goto cleanup;
  }

  // Register GOP Protocol
  Status = gBS->InstallMultipleProtocolInterfaces (&ImageHandle, &gEfiDevicePathProtocolGuid, &DisplayDevicePath, &gEfiGraphicsOutputProtocolGuid, &mFrameBuffer, NULL);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to Register GOP Protocol!\n"));
  }

cleanup:
  // Free Memory Buffers
  if (EFI_ERROR (Status)) {
    FreeMemoryBuffers ();
  }

  return Status;
}
