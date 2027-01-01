#include <Library/ClockImplLib.h>

MTK_CLOCK_DESC gClocks[] = {
  {
    .Id    = 0,
    .Name  = "clk26m",
    .Type  = ClockTypeFixed,
    .Fixed = 26000000
  },
  {
    .Id         = 1,
    .Name       = "mminfra_gce_d",
    .Controller = ClkMmInfra,
    .Type       = ClockTypeGate,
    .Gate       = {
      .SetOffset    = 0x104,
      .ClearOffset  = 0x108,
      .StatusOffset = 0x100,
      .GateShift    = 0,
      .Parent       = 0
    }
  },
  {
    .Id         = 2,
    .Name       = "mminfra_gce_m",
    .Controller = ClkMmInfra,
    .Type       = ClockTypeGate,
    .Gate       = {
      .SetOffset    = 0x104,
      .ClearOffset  = 0x108,
      .StatusOffset = 0x100,
      .GateShift    = 1,
      .Parent       = 0
    }
  },
  {
    .Id         = 3,
    .Name       = "mminfra_gce_26m",
    .Controller = ClkMmInfra,
    .Type       = ClockTypeGate,
    .Gate       = {
      .SetOffset    = 0x114,
      .ClearOffset  = 0x118,
      .StatusOffset = 0x110,
      .GateShift    = 17,
      .Parent       = 0
    }
  },
};

UINTN gClockCount = ARRAY_SIZE (gClocks);
