#include <Uefi.h>

#include <Library/BaseMemoryLib.h>
#include <Library/BitmapLib.h>
#include <Library/KeypadDeviceLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/MemoryMapHelperLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include <Protocol/MtkPmic.h>

//
// Keypad Matrix Registers
//
#define KP_MEM1       0x04
#define KP_MEM_STRIDE 0x04
#define KP_MEM_COUNT  5

#define KEY_VOLUME_DOWN 0x00

#define KEY_SOURCE_MATRIX    0
#define KEY_SOURCE_PMIC      1

#define PMIC_KEY_POWER       1
#define PMIC_KEY_HOME        2

STATIC EFI_MEMORY_REGION_DESCRIPTOR mKeypadRegion;

typedef struct {
  KEY_CONTEXT EfiKeyContext;
  UINT32      HardwareKey;
  UINT8       Source;
  UINT8       PmicKey;
} KEY_CONTEXT_PRIVATE;

UINTN gBitmapScanCodes[BITMAP_NUM_WORDS(0x18)]    = {0};
UINTN gBitmapUnicodeChars[BITMAP_NUM_WORDS(0x7f)] = {0};

EFI_KEY_DATA gKeyDataPowerDown      = {.Key = {.ScanCode = SCAN_RIGHT,}};
EFI_KEY_DATA gKeyDataPowerUp        = {.Key = {.ScanCode = SCAN_LEFT,}};
EFI_KEY_DATA gKeyDataPowerLongpress = {.Key = {.ScanCode = SCAN_ESC,}};

#define MS2NS(ms) (((UINT64)(ms)) * 1000000ULL)

STATIC
inline
VOID
KeySetState (
  UINT16  ScanCode,
  CHAR16  UnicodeChar,
  BOOLEAN Value)
{
  if (ScanCode && ScanCode < 0x18) {
    if (Value) {
      BitmapSet(gBitmapScanCodes, ScanCode);
    } else {
      BitmapClear(gBitmapScanCodes, ScanCode);
    }
  }

  if (UnicodeChar && UnicodeChar < 0x7f) {
    if (Value) {
      BitmapSet(gBitmapUnicodeChars, ScanCode);
    } else {
      BitmapClear(gBitmapUnicodeChars, ScanCode);
    }
  }
}

STATIC
inline
BOOLEAN
KeyGetState (
  UINT16 ScanCode,
  CHAR16 UnicodeChar)
{
  if (ScanCode && ScanCode < 0x18) {
    if (!BitmapTest(gBitmapScanCodes, ScanCode)) {
      return FALSE;
    }
  }

  if (UnicodeChar && UnicodeChar < 0x7f) {
    if (!BitmapTest(gBitmapUnicodeChars, ScanCode)) {
      return FALSE;
    }
  }

  return TRUE;
}

STATIC
inline
VOID
LibKeyInitializeKeyContext (KEY_CONTEXT *Context)
{
  SetMem(&Context->KeyData, sizeof(Context->KeyData), 0);

  Context->Time      = 0;
  Context->State     = KEYSTATE_RELEASED;
  Context->Repeat    = FALSE;
  Context->Longpress = FALSE;
}

STATIC
inline
VOID
LibKeyUpdateKeyStatus (
  KEY_CONTEXT       *Context,
  KEYPAD_RETURN_API *KeypadReturnApi,
  BOOLEAN            IsPressed,
  UINT64             Delta)
{
  // Keep Track of the Actual State
  KeySetState (Context->KeyData.Key.ScanCode, Context->KeyData.Key.UnicodeChar, IsPressed);

  // Update Key Time
  Context->Time += Delta;

  switch (Context->State) {
    case KEYSTATE_RELEASED:
      if (IsPressed) {
        // Change to Pressed
        Context->Time  = 0;
        Context->State = KEYSTATE_PRESSED;
      }

      break;

    case KEYSTATE_PRESSED:
      if (IsPressed) {
        // Key Repeat
        if (Context->Repeat && Context->Time >= MS2NS(100)) {
          KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &Context->KeyData);
          Context->Time   = 0;
          Context->Repeat = TRUE;
        } else if (!Context->Longpress && Context->Time >= MS2NS(500)) {
          // Handle Key Combos
          if (Context->KeyData.Key.UnicodeChar == CHAR_CARRIAGE_RETURN) {
            if (KeyGetState (SCAN_DOWN, 0)) {
              // Report SCAN_RIGHT
              KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &gKeyDataPowerDown);
            } else if (KeyGetState (SCAN_UP, 0)) {
              // Report SCAN_LEFT
              KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &gKeyDataPowerUp);
            } else {
              // Report SCAN_ESC
              KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &gKeyDataPowerLongpress);
            }
          } else { // Post first Keyrepeat Event
            // only Start Keyrepeat if we're not doing a Combo
            if (!KeyGetState (0, CHAR_CARRIAGE_RETURN)) {
              KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &Context->KeyData);
              Context->Time   = 0;
              Context->Repeat = TRUE;
            }
          }

          Context->Longpress = TRUE;
        }
      } else {
        if (!Context->Longpress) {
          // We Supressed Down, so Report it Now
          KeypadReturnApi->PushEfikeyBufTail (KeypadReturnApi, &Context->KeyData);
          Context->State = KEYSTATE_LONGPRESS_RELEASE;
        } else if (Context->Time >= MS2NS(10)) {
          // We Reported another Key Already
          Context->Time      = 0;
          Context->Repeat    = FALSE;
          Context->Longpress = FALSE;
          Context->State     = KEYSTATE_RELEASED;
        }
      }

      break;

    case KEYSTATE_LONGPRESS_RELEASE:
      // Change to Released
      Context->Time      = 0;
      Context->Repeat    = FALSE;
      Context->Longpress = FALSE;
      Context->State     = KEYSTATE_RELEASED;
      break;

    default:
      ASSERT(FALSE);
      break;
  }
}

STATIC KEY_CONTEXT_PRIVATE KeyContextVolumeUp;
STATIC KEY_CONTEXT_PRIVATE KeyContextVolumeDown;
STATIC KEY_CONTEXT_PRIVATE KeyContextPower;

STATIC KEY_CONTEXT_PRIVATE *KeyList[] = { &KeyContextVolumeUp, &KeyContextVolumeDown, &KeyContextPower };
STATIC MTK_PMIC_PROTOCOL *mPmicProtocol;

STATIC
VOID
KeypadInitializeKeyContextPrivate (KEY_CONTEXT_PRIVATE *Context)
{
  Context->HardwareKey = 0;
  Context->Source      = KEY_SOURCE_MATRIX;
  Context->PmicKey     = 0;
}

STATIC
KEY_CONTEXT_PRIVATE*
KeypadKeyCodeToKeyContext (UINT32 KeyCode)
{
  if (KeyCode == 115) {
    return &KeyContextVolumeUp;
  } else if (KeyCode == 116) {
    return &KeyContextVolumeDown;
  } else if (KeyCode == 117) {
    return &KeyContextPower;
  }

  return NULL;
}

STATIC
BOOLEAN
KeypadMatrixKeyPressed (UINT32 HwKeyCode)
{
  UINTN  RegisterIndex;
  UINTN  RegisterOffset;
  UINT16 State;
  UINT16 KeyMemory[KP_MEM_COUNT];
  UINTN  Index;

  RegisterIndex = HwKeyCode / 16;
  if (RegisterIndex >= KP_MEM_COUNT) {
    return FALSE;
  }

  for (Index = 0; Index < KP_MEM_COUNT; Index++) {
    RegisterOffset = KP_MEM1 + Index * KP_MEM_STRIDE;
    KeyMemory[Index] = MmioRead16 (mKeypadRegion.Address + RegisterOffset);
  }

  State = KeyMemory[RegisterIndex];

  return (State & (1 << (HwKeyCode % 16))) == 0;
}

RETURN_STATUS
EFIAPI
KeypadDeviceConstructor ()
{
  EFI_STATUS           Status;
  KEY_CONTEXT_PRIVATE *StaticContext;
  UINTN                Index;

  // Reset all keys
  for (Index = 0; Index < (sizeof(KeyList) / sizeof(KeyList[0])); Index++) {
    KeypadInitializeKeyContextPrivate(KeyList[Index]);
  }

  // Locate Keypad region.
  Status = LocateMemoryRegionByName ("Keypad", &mKeypadRegion);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_ERROR, "Failed to locate Keypad MMIO region: %r\n", Status));
    return RETURN_NOT_FOUND;
  }

  // Configure keys

  /// Volume Down Button
  StaticContext              = KeypadKeyCodeToKeyContext (116);
  StaticContext->HardwareKey = KEY_VOLUME_DOWN;
  StaticContext->Source      = KEY_SOURCE_MATRIX;

  // Volume Up and Power are provided by the PMIC protocol.
  StaticContext          = KeypadKeyCodeToKeyContext (115);
  StaticContext->Source  = KEY_SOURCE_PMIC;
  StaticContext->PmicKey = PMIC_KEY_HOME;

  StaticContext          = KeypadKeyCodeToKeyContext (117);
  StaticContext->Source  = KEY_SOURCE_PMIC;
  StaticContext->PmicKey = PMIC_KEY_POWER;

  return RETURN_SUCCESS;
}

EFI_STATUS
EFIAPI
KeypadDeviceReset (KEYPAD_DEVICE_PROTOCOL *This)
{
  LibKeyInitializeKeyContext (&KeyContextVolumeUp.EfiKeyContext);
  KeyContextVolumeUp.EfiKeyContext.KeyData.Key.ScanCode = SCAN_UP;

  LibKeyInitializeKeyContext(&KeyContextVolumeDown.EfiKeyContext);
  KeyContextVolumeDown.EfiKeyContext.KeyData.Key.ScanCode = SCAN_DOWN;

  LibKeyInitializeKeyContext (&KeyContextPower.EfiKeyContext);
  KeyContextPower.EfiKeyContext.KeyData.Key.ScanCode = SCAN_ESC;

  return EFI_SUCCESS;
}

STATIC
BOOLEAN
KeypadKeyPressed (
  IN KEY_CONTEXT_PRIVATE  *Context
  )
{
  EFI_STATUS Status;
  BOOLEAN    Pressed;

  if (Context->Source == KEY_SOURCE_MATRIX) {
    return KeypadMatrixKeyPressed (Context->HardwareKey);
  }

  if (mPmicProtocol == NULL) {
    Status = gBS->LocateProtocol (&gMediaTekPmicProtocolGuid, NULL, (VOID **)&mPmicProtocol);
    if (EFI_ERROR (Status)) {
      return FALSE;
    }
  }

  Pressed = FALSE;
  if (Context->PmicKey == PMIC_KEY_POWER) {
    mPmicProtocol->PowerButtonPressed (&Pressed);
  } else if (Context->PmicKey == PMIC_KEY_HOME) {
    mPmicProtocol->HomeButtonPressed (&Pressed);
  }

  return Pressed;
}

EFI_STATUS
KeypadDeviceGetKeys (
  KEYPAD_DEVICE_PROTOCOL *This,
  KEYPAD_RETURN_API      *KeypadReturnApi,
  UINT64                  Delta)
{
  KEY_CONTEXT_PRIVATE *Context;

  Context = &KeyContextVolumeUp;
  LibKeyUpdateKeyStatus (&Context->EfiKeyContext, KeypadReturnApi, KeypadKeyPressed (Context), Delta);

  Context = &KeyContextVolumeDown;
  LibKeyUpdateKeyStatus (&Context->EfiKeyContext, KeypadReturnApi, KeypadKeyPressed (Context), Delta);

  Context = &KeyContextPower;
  LibKeyUpdateKeyStatus (&Context->EfiKeyContext, KeypadReturnApi, KeypadKeyPressed (Context), Delta);

  return EFI_SUCCESS;
}
