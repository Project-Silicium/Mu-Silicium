#ifndef _FRAME_BUFFER_H_
#define _FRAME_BUFFER_H_

//
// Format Details
//
#define FB_WIDTH     FixedPcdGet32 (PcdFrameBufferWidth)
#define FB_HEIGHT    FixedPcdGet32 (PcdFrameBufferHeight)
#define FB_BPP      (FixedPcdGet8  (PcdFrameBufferColorDepth) / 8)
#define FB_STRIDE    FB_WIDTH * FB_BPP

//
// Memory
//
#define FB_LENGTH    FB_WIDTH * FB_HEIGHT * FB_BPP

//
// Delay
//
#define FB_DELAY_US  10000

//
// Draw Colors
//
#define FG_COLOR     0xFFFFFFFF
#define BG_COLOR     0x00000000

//
// Frame Buffer Position
//
typedef struct {
  UINT32 XPos;
  UINT32 YPos;
} EFI_FRAME_BUFFER_POSITION;

#endif /* _FRAME_BUFFER_H_ */
