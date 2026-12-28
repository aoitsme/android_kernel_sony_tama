/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 * Author: Michal Wilczynski <m.wilczynski@samsung.com>
 */
#ifndef __LZ4_FREESTANDING_LIMITS_H__
#define __LZ4_FREESTANDING_LIMITS_H__

#include <linux/kernel.h>

/* In GNU89 lz4.c uses this in a #if, where 4.9's ~0U is too wide. */
#undef UINT_MAX
#define UINT_MAX (2U * __INT_MAX__ + 1U)

#endif
