/* SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause */
/*
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 * Author: Michal Wilczynski <m.wilczynski@samsung.com>
 *
 * Kernel build environment for the verbatim LZ4 v1.12.0 sources in
 * upstream/. Replace those files with a later release rather than patching
 * them in place.
 */

#ifndef __LZ4_DEPS_H__
#define __LZ4_DEPS_H__

#include <linux/build_bug.h>
#include <linux/compiler.h>
#include <linux/string.h>
#include <linux/types.h>

/* Each wrapper builds only the upstream routines it calls. */
#define LZ4LIB_VISIBILITY static __maybe_unused
#define LZ4_STATIC_LINKING_ONLY
#define LZ4_PUBLISH_STATIC_FUNCTIONS
#define LZ4_STATIC_LINKING_ONLY_DISABLE_DECOMPRESS_FAST
#define LZ4_DISABLE_DEPRECATE_WARNINGS 1

/*
 * Workspaces come from the caller. Select heap mode so that unused entry
 * points never put LZ4HC's optimal-parser workspace on the stack.
 */
#define LZ4_USER_MEMORY_FUNCTIONS
#define LZ4_HEAPMODE 1
#define LZ4HC_HEAPMODE 1

static void *LZ4_malloc(size_t size)
{
	return NULL;
}

static void *LZ4_calloc(size_t n, size_t size)
{
	return NULL;
}

static void LZ4_free(void *p)
{
}

/* Where unaligned accesses are expensive, use packed loads/stores. */
#ifdef CONFIG_HAVE_EFFICIENT_UNALIGNED_ACCESS
#define LZ4_FORCE_MEMORY_ACCESS 0
#else
#define LZ4_FORCE_MEMORY_ACCESS 1
#endif

/* Keep the kernel's compiler flags on PPC64LE (see 080b6f407635). */
#define optimize(level)
/* Use the kernel macro rather than expanding it inside an attribute. */
#define LZ4_FORCE_NOINLINE static noinline

/* Leave the public names available for the kernel wrappers. */
#define LZ4_compress_fast		__lz4_compress_fast
#define LZ4_compress_default		__lz4_compress_default
#define LZ4_compress_destSize		__lz4_compress_destSize
#define LZ4_resetStream			__lz4_resetStream
#define LZ4_loadDict			__lz4_loadDict
#define LZ4_saveDict			__lz4_saveDict
#define LZ4_compress_fast_continue	__lz4_compress_fast_continue

#define LZ4_decompress_safe		__lz4_decompress_safe
#define LZ4_decompress_safe_partial	__lz4_decompress_safe_partial
#define LZ4_setStreamDecode		__lz4_setStreamDecode
#define LZ4_decompress_safe_continue	__lz4_decompress_safe_continue
#define LZ4_decompress_safe_usingDict	__lz4_decompress_safe_usingDict

#define LZ4_compress_HC			__lz4_compress_HC
#define LZ4_resetStreamHC		__lz4_resetStreamHC
#define LZ4_loadDictHC			__lz4_loadDictHC
#define LZ4_compress_HC_continue	__lz4_compress_HC_continue
#define LZ4_saveDictHC			__lz4_saveDictHC

#include "upstream/lz4.h"

#endif /* __LZ4_DEPS_H__ */
