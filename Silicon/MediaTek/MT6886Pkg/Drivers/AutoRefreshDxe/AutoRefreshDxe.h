#ifndef AUTO_REFRESH_DXE_H_
#define AUTO_REFRESH_DXE_H_

typedef struct {
  UINT32 SectionTable[0x4000];
  UINT64 Commands[16];
  UINT8  Reserved[0x1000 - 16 * 8];
  UINT32 PageTable[256];
  UINT8  FaultTarget[256];
} GCE_DISPLAY_LOOP;

#define GCE_DISPLAY_THREAD        GCE_THREAD (3)
#define GCE_DISPLAY_PRIORITY      2
#define MTK_SIP_IOMMU_CONTROL     0xC2000514
#define IOMMU_SECURE_BANK_INIT    0x400

// Hypervisor M4U calls
#define HYP_PMM_GET_TYPE2_ENABLED 0xBB00FFA4
#define HYP_PMM_TYPE2_INVALIDATE  0xBB00FFA7
#define HYP_PMM_MM_TABLE          0

#define GCE_MUTEX                 ((1 << 16) | 0x1000)
#define GCE_DSI0                  ((2 << 16) | 0x7000)
#define GCE_DSI0_TE               358
#define GCE_DSI0_FRAME_DONE       313

#define GCE_INST(Op, Addr, Value) (((UINT64)(Op) << 56) | ((UINT64)(Addr) << 32) | (UINT32)(Value))
#define GCE_CLEAR(Event)          GCE_INST (0x20, Event, BIT31)
#define GCE_WAIT_CLEAR(Event)     GCE_INST (0x20, Event, BIT31 | BIT15 | BIT0)
#define GCE_WRITE(Reg, Value)     GCE_INST (0x90, Reg, Value)
#define GCE_MASK(Mask)            GCE_INST (0x02, 0, ~(Mask))
#define GCE_POLL_ZERO(Reg)        GCE_INST (0x08, (Reg) | BIT0, 0)
#define GCE_ADD_SPR0(Value)       GCE_INST (0xA0, BIT23 | BIT22 | BIT16, Value)
#define GCE_JUMP_ABS(Pc)          GCE_INST (0x10, BIT0, Pc)

VOID
InitDisplayMmu (IN UINTN Mmu, IN GCE_DISPLAY_LOOP *Loop);

EFI_STATUS
InstallDisplayTable (IN UINTN Mmu, IN GCE_DISPLAY_LOOP *Loop, IN UINTN FrameBuffer, IN UINTN FrameBufferLength);

#endif
