/**
  Copyright (c) 2014, Samsung Electronics Co., Ltd.
  Copyright (c) 2026, Project Silicium.

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.
**/

#ifndef _HYP_LOADER_H_
#define _HYP_LOADER_H_

#include <Library/PcdLib.h>

//
// SMC Function IDs
//
#define VMM_CALL_MAGIC_64    (0xC2000400)
#define VMM_CALL_MAGIC_32    (0x82000400)

//
// VMM Start Arguments
//
#define VMM_MODE_AARCH32     (0)
#define VMM_MODE_AARCH64     (1)
#define VMM_STACK_OFFSET     (SIZE_1KB * 8)

#endif /* _HYP_LOADER_H_ */
