#ifndef _SPMI_DXE_H_
#define _SPMI_DXE_H_

#define PMIF_FSM_SHIFT         1
#define PMIF_FSM_MASK          (BIT0 | BIT1 | BIT2)
#define PMIF_FSM_IDLE          0
#define PMIF_FSM_WAIT_VLDCLR   6
#define PMIF_CMD_EXT_REG_LONG  3
#define PMIF_CMD_SHIFT         30
#define PMIF_SID_SHIFT         24
#define PMIF_WRITE_FLAG        BIT29

#endif // _SPMI_DXE_H_
