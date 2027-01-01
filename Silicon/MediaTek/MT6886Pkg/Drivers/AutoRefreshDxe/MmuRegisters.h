#ifndef MMU_REGISTERS_H_
#define MMU_REGISTERS_H_

// Display M4U bank 0
#define DISP_MMU_PT_BASE           0x000
#define DISP_MMU_INVALIDATE        0x020
#define DISP_MMU_INV_SEL           0x02C
#define DISP_MMU_MISC_CTRL         0x048
#define DISP_MMU_DCM_DIS           0x050
#define DISP_MMU_CTRL              0x110
#define DISP_MMU_IVRP_PADDR        0x114
#define DISP_MMU_INT_CONTROL0      0x120
#define DISP_MMU_INT_MAIN_CONTROL  0x124
#define DISP_MMU_MAIN_FAULTS       0x1FBF
#define DISP_MMU_CPE_DONE          0x12C

#define DISP_MMU_INVALIDATE_ALL    BIT1

#define DISP_MMU_MISC_CLEAR        (BIT19 | BIT17 | BIT3 | BIT1)

#define DISP_MMU_MONITOR           BIT1
#define DISP_MMU_SYNC_INVALIDATE   BIT3

#define DISP_MMU_L2_FAULTS         (BIT6 | BIT5 | BIT1 | BIT0)
#define DISP_MMU_FAULT_CLEAR       BIT12

#define PTE_TABLE                 (BIT3 | BIT0)                 // NS table
#define PTE_SECTION               (BIT19 | (0xC4 << 10) | BIT1) // NS, nG, S, TEX=1
#define PTE_PAGE                  ((0xC4 << 4) | BIT1)          // nG, S, TEX=1

#define SECTION_SHIFT             20
#define SECTION_MASK              (SIZE_1MB - 1)

#endif
