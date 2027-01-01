#ifndef GCE_REGISTERS_H_
#define GCE_REGISTERS_H_

#define GCE_LOADED_THREADS      0x018
#define GCE_SLOT_CYCLES         0x030
#define GCE_ACTIVE_SLOT_CYCLES  0x3200
#define GCE_BUS_GCTL            0x040
#define GCE_GCTL_VALUE          0x048

#define GCE_PC_SHIFT            3

#define GCE_THR_RESET           0x00
#define GCE_THR_ENABLE          0x04
#define GCE_THR_SUSPEND         0x08
#define GCE_THR_IRQ_STATUS      0x10
#define GCE_THR_IRQ_ENABLE      0x14
#define GCE_THR_PC              0x20
#define GCE_THR_END             0x24
#define GCE_THR_WAIT_TOKEN      0x30
#define GCE_THR_CFG             0x40
#define GCE_THR_INST_CYCLES     0x50
#define GCE_THR_SPR0            0x60

#define GCE_ULTRA_EN            BIT0

#define GCE_APSRC_REQUEST       (BIT17 | BIT1)
#define GCE_THREAD(Index)       (0x100 + (Index) * 0x80)

#define GCE_IRQ_ERROR           (BIT1 | BIT4)


#endif
