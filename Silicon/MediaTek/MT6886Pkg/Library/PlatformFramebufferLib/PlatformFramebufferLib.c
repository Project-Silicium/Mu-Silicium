#include <Library/MemoryMapHelperLib.h>
#include <Library/IoLib.h>

#include "Registers.h"

VOID
RefreshFramebuffer (VOID)
{
  EFI_STATUS Status;
  EFI_MEMORY_REGION_DESCRIPTOR DSI0Region;
  EFI_MEMORY_REGION_DESCRIPTOR DispMutexRegion;

  UINT32 Register;

  // Locate "DSI0" Memory Region
  Status = LocateMemoryRegionByName ("DSI0", &DSI0Region);
  if (EFI_ERROR (Status)) {
    return;
  }

  Status = LocateMemoryRegionByName ("Display Mutex", &DispMutexRegion);
  if (EFI_ERROR (Status)) {
    return;
  }

  Register = MmioRead32 (DSI0Region.Address + DSI_SHADOW_DEBUG);
  MmioWrite32 (DSI0Region.Address + DSI_SHADOW_DEBUG, Register | DSI_BYPASS_SHADOW | DSI_READ_WORKING);

  Register = MmioRead32 (DSI0Region.Address + DSI_CON_CTRL);
  MmioWrite32 (DSI0Region.Address + DSI_CON_CTRL, Register & ~DSI_CM_MODE_WAIT_DATA_EVERY_LINE_EN);

  Register = MmioRead32 (DSI0Region.Address + DSI_CMD_TYPE1_HS);
  MmioWrite32 (DSI0Region.Address + DSI_CMD_TYPE1_HS, Register | CMD_HS_HFP_BLANKING_HS_EN);

  MmioWrite32 (DSI0Region.Address + DSI_CMDQ0, DSI_WRITE_MEMORY_START);
  MmioWrite32 (DSI0Region.Address + DSI_CMDQ_SIZE, 1 | CMDQ_SIZE_SEL);

  MemoryFence ();

  MmioWrite32 (DispMutexRegion.Address + DISP_REG_MUTEX_EN (0), MUTEX_ENABLE);

  Register = MmioRead32 (DSI0Region.Address + DSI_START);
  MmioWrite32 (DSI0Region.Address + DSI_START, Register & ~DSI_START_EN);
  Register = MmioRead32 (DSI0Region.Address + DSI_START);
  MmioWrite32 (DSI0Region.Address + DSI_START, Register | DSI_START_EN);

  while((MmioRead32 (DSI0Region.Address + DSI_INTSTA) & DSI_BUSY) != 0);
}