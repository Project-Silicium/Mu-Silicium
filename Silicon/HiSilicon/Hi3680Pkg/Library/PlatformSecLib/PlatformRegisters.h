#ifndef _PLATFORM_REGISTERS_H_
#define _PLATFORM_REGISTERS_H_

//
// ARM SP805 WDT Register Offsets
//
#define WD0_CONTROL  0x008
#define WD0_INTCLR   0x00C
#define WD0_LOCK     0xC00

//
// WD0_LOCK Register Values
//
#define WD0_UNLOCK   0x1ACCE551

#endif /* _PLATFORM_REGISTERS_H_ */
