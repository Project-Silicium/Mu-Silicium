#ifndef _SIMPLE_FB_H_
#define _SIMPLE_FB_H_

#include <Library/PcdLib.h>

//
// Frame Buffer Format
//
#define FB_WIDTH        FixedPcdGet32 (PcdFrameBufferWidth)
#define FB_HEIGHT       FixedPcdGet32 (PcdFrameBufferHeight)
#define FB_COLOR_DEPTH  FixedPcdGet32 (PcdFrameBufferColorDepth)
#define FB_BPP         (FB_COLOR_DEPTH / 8)

#endif /* _SIMPLE_FB_H_ */
