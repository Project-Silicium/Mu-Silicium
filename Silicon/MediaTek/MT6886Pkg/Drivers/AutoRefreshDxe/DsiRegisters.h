#ifndef DSI_REGISTERS_H_
#define DSI_REGISTERS_H_

#define DSI_START                            0x000
#define DSI_INTSTA                           0x00C

#define DSI_CON_CTRL                         0x010

#define DSI_MODE_CTRL                        0x014
#define DSI_TXRX_CTRL                        0x018

#define DSI_CMDQ_SIZE                        0x060

#define DSI_CMD_TYPE1_HS                     0x06C

#define DSI_SHADOW_DEBUG                     0x190
#define DSI_CMDQ0                            0xD00

#define DSI_START_EN                         BIT0
#define DSI_BUSY                             BIT31

#define DSI_CM_MODE_WAIT_DATA_EVERY_LINE_EN  BIT24

#define DSI_MODE_MASK                        (BIT1 | BIT0)

#define DSI_EXT_TE_EN                        BIT9
#define DSI_HSTX_CKLP_EN                     BIT16

#define CMDQ_SIZE_SEL                        BIT15

#define CMD_HS_HFP_BLANKING_HS_EN            BIT16

#define DSI_BYPASS_SHADOW                    BIT1
#define DSI_READ_WORKING                     BIT2

#define DSI_WRITE_MEMORY_START               0x002C3909

#endif
