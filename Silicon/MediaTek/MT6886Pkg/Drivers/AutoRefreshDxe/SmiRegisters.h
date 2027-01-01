#ifndef SMI_REGISTERS_H_
#define SMI_REGISTERS_H_

#define LARB_NONSEC_CON(Port)  (0x380 + (Port) * 4)

#define LARB_MMU_EN            BIT0
#define LARB0_PORTS            11
#define LARB1_PORTS            6
#define LARB0_OVL1_2L          6
#define LARB1_OVL1_2L          2

#endif
