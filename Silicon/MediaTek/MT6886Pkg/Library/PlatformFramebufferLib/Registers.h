#ifndef _REGISTERS_H_
#define _REGISTERS_H_

#define DSI_START                            0x000
#define DSI_START_EN                         BIT0
#define DSI_INTSTA                           0x00C
#define DSI_BUSY                             BIT31

#define DSI_CON_CTRL                         0x010
#define DSI_CM_MODE_WAIT_DATA_EVERY_LINE_EN  BIT24

#define DSI_CMDQ_SIZE                        0x060
#define CMDQ_SIZE                            0xFF
#define CMDQ_SIZE_SEL                        BIT15

#define DSI_CMD_TYPE1_HS                     0x06C
#define CMD_HS_HFP_BLANKING_HS_EN            BIT16

#define DSI_SHADOW_DEBUG                     0x190
#define DSI_CMDQ0                            0xD00
#define DSI_BYPASS_SHADOW                    BIT1
#define DSI_READ_WORKING                     BIT2

#define DISP_REG_MUTEX_EN(n)                 (0x20 + 0x20 * (n))
#define MUTEX_ENABLE                         BIT0
#define DSI_POLL_LIMIT                       1000000

#define DSI_WRITE_MEMORY_START               0x002C3909

#endif // _REGISTERS_H_