#include <Uefi.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/GraphicsOutput.h>

/* Qualcomm ChargerEx Protocol (from QcomPkg/Include/Protocol/EFIChargerEx.h) */
STATIC EFI_GUID mChargerExProtocolGuid = {
  0x6edc8a6d, 0x2663, 0x43cd, { 0x90, 0xff, 0x46, 0x21, 0xff, 0xd1, 0x0d, 0xf5 }
};

typedef EFI_STATUS (EFIAPI *EFI_CHARGER_EX_GET_CHARGER_PRESENCE)(OUT BOOLEAN *pChargerPresent);
typedef EFI_STATUS (EFIAPI *EFI_CHARGER_EX_GET_BATTERY_PRESENCE)(OUT BOOLEAN *pBatteryPresent);
typedef EFI_STATUS (EFIAPI *EFI_CHARGER_EX_GET_BATTERY_VOLTAGE)(OUT UINT32 *pBatteryVoltagemV);
typedef EFI_STATUS (EFIAPI *EFI_CHARGER_EX_IS_OFFMODE_CHARGING)(OUT BOOLEAN *bOffModeCharging);
typedef EFI_STATUS (EFIAPI *EFI_CHARGER_EX_IS_POWER_OK)(IN UINT32 PowerType, OUT VOID *PowerTypeInfo);

typedef struct {
  UINT64                              Revision;
  EFI_CHARGER_EX_GET_CHARGER_PRESENCE GetChargerPresence;
  EFI_CHARGER_EX_GET_BATTERY_PRESENCE GetBatteryPresence;
  EFI_CHARGER_EX_GET_BATTERY_VOLTAGE  GetBatteryVoltage;
  EFI_CHARGER_EX_IS_OFFMODE_CHARGING  IsOffModeCharging;
  EFI_CHARGER_EX_IS_POWER_OK          IsPowerOk;
} EFI_CHARGER_EX_PROTOCOL;

STATIC
UINT32
EstimateSocFromMv (
  IN UINT32 Mv
  )
{
  if (Mv <= 3400) {
    return 0;
  }
  if (Mv >= 4350) {
    return 100;
  }
  return ((Mv - 3400) * 100) / (4350 - 3400);
}

STATIC
VOID
FillRect (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop,
  IN UINTN                         X,
  IN UINTN                         Y,
  IN UINTN                         W,
  IN UINTN                         H,
  IN UINT8                         R,
  IN UINT8                         G,
  IN UINT8                         B
  )
{
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL Pixel;

  if (Gop == NULL || W == 0 || H == 0) {
    return;
  }

  Pixel.Blue     = B;
  Pixel.Green    = G;
  Pixel.Red      = R;
  Pixel.Reserved = 0;

  Gop->Blt (Gop, &Pixel, EfiBltVideoFill, 0, 0, X, Y, W, H, 0);
}

STATIC
VOID
DrawBatteryUi (
  IN EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop,
  IN BOOLEAN                       ChargerPresent,
  IN BOOLEAN                       BatteryPresent,
  IN UINT32                        VoltageMv,
  IN UINT32                        Soc,
  IN UINTN                         AnimTick
  )
{
  UINTN W, H;
  UINTN BoxW, BoxH, BoxX, BoxY;
  UINTN CapW, CapH, CapX, CapY;
  UINTN Border = 10;
  UINTN Pad    = 14;
  UINTN InnerX, InnerY, InnerW, InnerH;
  UINTN FillH, FillY;
  UINT8 Fr, Fg, Fb;

  if (Gop == NULL || Gop->Mode == NULL || Gop->Mode->Info == NULL) {
    return;
  }

  W = Gop->Mode->Info->HorizontalResolution;
  H = Gop->Mode->Info->VerticalResolution;

  /* Place vertical battery cleanly in the lower half (top 52% stays clear for text) */
  BoxH = (H * 28) / 100;
  if (BoxH < 240) BoxH = 240;
  if (BoxH > 680) BoxH = 680;
  BoxW = (BoxH * 58) / 100;
  BoxX = (W - BoxW) / 2;
  BoxY = (H * 56) / 100;

  CapW = BoxW / 3;
  CapH = 28;
  CapX = (W - CapW) / 2;
  CapY = BoxY - CapH;

  /* Battery cap */
  FillRect (Gop, CapX, CapY, CapW, CapH, 0xB0, 0xB8, 0xC4);

  /* Battery outer border */
  FillRect (Gop, BoxX, BoxY, BoxW, Border, 0xD0, 0xD8, 0xE2);
  FillRect (Gop, BoxX, BoxY + BoxH - Border, BoxW, Border, 0xD0, 0xD8, 0xE2);
  FillRect (Gop, BoxX, BoxY, Border, BoxH, 0xD0, 0xD8, 0xE2);
  FillRect (Gop, BoxX + BoxW - Border, BoxY, Border, BoxH, 0xD0, 0xD8, 0xE2);

  /* Clear inner area to pure AMOLED black */
  InnerX = BoxX + Border + Pad;
  InnerY = BoxY + Border + Pad;
  InnerW = BoxW - 2 * (Border + Pad);
  InnerH = BoxH - 2 * (Border + Pad);
  FillRect (Gop, InnerX, InnerY, InnerW, InnerH, 0x00, 0x00, 0x00);

  if (!BatteryPresent) {
    /* Red warning bar if battery not detected */
    FillRect (Gop, InnerX, InnerY + InnerH / 2 - 20, InnerW, 40, 0xFF, 0x33, 0x33);
    return;
  }

  /* Pick fill color */
  if (ChargerPresent) {
    if (Soc >= 95) {
      Fr = 0x00; Fg = 0xC8; Fb = 0xFF; /* Cyan: Full */
    } else {
      Fr = 0x00; Fg = 0xE6; Fb = 0x76; /* Vivid Green: Charging */
    }
  } else {
    if (Soc <= 15) {
      Fr = 0xFF; Fg = 0x3B; Fb = 0x30; /* Red: Low */
    } else {
      Fr = 0xFF; Fg = 0xB3; Fb = 0x00; /* Amber: Unplugged */
    }
  }

  FillH = (InnerH * Soc) / 100;
  if (FillH < 12 && Soc > 0) {
    FillH = 12;
  }
  if (FillH > InnerH) {
    FillH = InnerH;
  }
  FillY = InnerY + (InnerH - FillH);
  FillRect (Gop, InnerX, FillY, InnerW, FillH, Fr, Fg, Fb);

  /* Animated charging pulse bar above current level when charging */
  if (ChargerPresent && Soc < 100 && (InnerH - FillH) > 24) {
    UINTN AvailH = InnerH - FillH - 18;
    UINTN Step   = (AnimTick % 6);
    UINTN PulseY = FillY - 18 - ((AvailH * Step) / 6);
    FillRect (Gop, InnerX + 12, PulseY, InnerW - 24, 10, 0x80, 0xFF, 0xB0);
  }
}

EFI_STATUS
EFIAPI
PsycheChargerMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS                    Status;
  EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop       = NULL;
  EFI_CHARGER_EX_PROTOCOL      *ChargerEx = NULL;
  BOOLEAN                       ChargerPresent = FALSE;
  BOOLEAN                       BatteryPresent = TRUE;
  BOOLEAN                       OffMode        = FALSE;
  UINT32                        VoltageMv      = 0;
  UINT32                        Soc            = 0;
  UINTN                         Tick           = 0;
  EFI_INPUT_KEY                 Key;

  gBS->LocateProtocol (&gEfiGraphicsOutputProtocolGuid, NULL, (VOID **)&Gop);
  Status = gBS->LocateProtocol (&mChargerExProtocolGuid, NULL, (VOID **)&ChargerEx);

  /* Pure black AMOLED screen clear */
  if (Gop != NULL && Gop->Mode != NULL && Gop->Mode->Info != NULL) {
    FillRect (Gop, 0, 0, Gop->Mode->Info->HorizontalResolution, Gop->Mode->Info->VerticalResolution, 0, 0, 0);
  }
  gST->ConOut->SetAttribute (gST->ConOut, EFI_LIGHTGRAY | EFI_BACKGROUND_BLACK);
  gST->ConOut->ClearScreen (gST->ConOut);
  gST->ConOut->EnableCursor (gST->ConOut, FALSE);

  while (TRUE) {
    if (ChargerEx != NULL) {
      if (ChargerEx->GetChargerPresence != NULL) {
        ChargerEx->GetChargerPresence (&ChargerPresent);
      }
      if (ChargerEx->GetBatteryPresence != NULL) {
        ChargerEx->GetBatteryPresence (&BatteryPresent);
      }
      if (ChargerEx->GetBatteryVoltage != NULL) {
        ChargerEx->GetBatteryVoltage (&VoltageMv);
      }
      if (ChargerEx->IsOffModeCharging != NULL) {
        ChargerEx->IsOffModeCharging (&OffMode);
      }
      Soc = EstimateSocFromMv (VoltageMv);
    }

    gST->ConOut->SetCursorPosition (gST->ConOut, 0, 1);
    gST->ConOut->SetAttribute (gST->ConOut, EFI_LIGHTCYAN | EFI_BACKGROUND_BLACK);
    Print (L"  Xiaomi 12X (psyche) - UEFI Offline Charging\r\n\r\n");

    if (EFI_ERROR (Status) || ChargerEx == NULL) {
      gST->ConOut->SetAttribute (gST->ConOut, EFI_LIGHTRED | EFI_BACKGROUND_BLACK);
      Print (L"  ChargerExProtocol: NOT FOUND (%r)\r\n", Status);
    } else {
      gST->ConOut->SetAttribute (gST->ConOut, (ChargerPresent ? EFI_LIGHTGREEN : EFI_YELLOW) | EFI_BACKGROUND_BLACK);
      Print (L"  Status   : %s          \r\n",
             ChargerPresent ? L"CHARGING (USB Connected)" : L"DISCHARGING (Unplugged)");

      gST->ConOut->SetAttribute (gST->ConOut, EFI_WHITE | EFI_BACKGROUND_BLACK);
      Print (L"  Battery  : %u mV (~%u%%)   Present: %s   \r\n",
             VoltageMv, Soc, BatteryPresent ? L"YES" : L"NO");
      Print (L"  OffMode  : %s   Tick: %u   \r\n",
             OffMode ? L"TRUE" : L"FALSE", (UINT32)Tick);
    }

    gST->ConOut->SetAttribute (gST->ConOut, EFI_LIGHTGRAY | EFI_BACKGROUND_BLACK);
    Print (L"\r\n  [Vol+] / [Power] Return to UEFI Menu   |   [Vol-] Power Off\r\n");

    DrawBatteryUi (Gop, ChargerPresent, BatteryPresent, VoltageMv, Soc, Tick);
    Tick++;

    /* Poll keys for 500 ms (10 x 50 ms) for responsive button handling */
    for (UINTN i = 0; i < 10; i++) {
      if (gST->ConIn != NULL && !EFI_ERROR (gST->ConIn->ReadKeyStroke (gST->ConIn, &Key))) {
        if (Key.ScanCode == SCAN_DOWN) {
          gST->ConOut->SetCursorPosition (gST->ConOut, 0, 9);
          Print (L"  Powering off...\r\n");
          gBS->Stall (300000);
          gRT->ResetSystem (EfiResetShutdown, EFI_SUCCESS, 0, NULL);
        }
        if (Key.ScanCode == SCAN_UP || Key.ScanCode == SCAN_ESC ||
            Key.UnicodeChar == CHAR_CARRIAGE_RETURN || Key.UnicodeChar == L' ') {
          gST->ConOut->ClearScreen (gST->ConOut);
          return EFI_SUCCESS;
        }
      }
      gBS->Stall (50000);
    }
  }
}
