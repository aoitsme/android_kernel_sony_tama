// SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause
/*
 * Copyright (C) 2011 - 2016, Yann Collet.
 * Copyright (C) 2016, Sven Schmidt <4sschmid@informatik.uni-hamburg.de>
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 * Author: Michal Wilczynski <m.wilczynski@samsung.com>
 *
 * LZ4 HC compressor -- kernel entry points
 *
 * The compressor is upstream's, in the verbatim lz4hc.c included below.
 * LZ4_compress_HC() takes the kernel's trailing wrkmem argument and forwards
 * to LZ4_compress_HC_extStateHC_fastReset(); the level-taking entry points
 * initialise the state at the size its level needs (see lz4hc_mem_compress()).
 */

#include "lz4_deps.h"

/*
 * lz4hc.c includes lz4.c with LZ4_COMMONDEFS_ONLY, which stops short of
 * LZ4_compressBound().  Supply it for lz4hc.c's internal use.
 */
static int LZ4_compressBound(int isize)
{
	return LZ4_COMPRESSBOUND(isize);
}

#include "upstream/lz4hc.c"

#include "lz4_kernel_api.h"
#include <linux/bug.h>
#include <linux/export.h>
#include <linux/module.h>

/* Catch any divergence from upstream's layout at build time. */
static_assert(sizeof(LZ4_streamHC_t) == LZ4_STREAMHC_MINSIZE);
static_assert(LZ4_STREAMHC_MINSIZE == LZ4HC_MEM_COMPRESS);
static_assert(LZ4_STREAMHC_EXTSIZE == LZ4HC_MEM_COMPRESS_OPT);
static_assert(LZ4HC_CLEVEL_OPT_MIN == LZ4HC_OPT_MIN_CLEVEL);

/*
 * At optimal-parser levels, LZ4_initStreamHC() makes the extra workspace
 * after the stream available to the parser without another allocation.
 */
static LZ4_streamHC_t *lz4hc_init(void *wrkmem, int compressionLevel)
{
	if (WARN_ON_ONCE(!wrkmem ||
			 !LZ4_isAligned(wrkmem, LZ4_streamHC_t_alignment())))
		return NULL;

	return LZ4_initStreamHC(wrkmem, lz4hc_mem_compress(compressionLevel));
}

int LZ4_compress_HC(const char *src, char *dst, int srcSize, int dstCapacity,
		    int compressionLevel, void *wrkmem)
{
	LZ4_streamHC_t *state;

	state = lz4hc_init(wrkmem, compressionLevel);
	if (!state)
		return 0;

	return LZ4_compress_HC_extStateHC_fastReset(state, src, dst, srcSize,
						    dstCapacity,
						    compressionLevel);
}
EXPORT_SYMBOL(LZ4_compress_HC);

void LZ4_resetStreamHC(LZ4_streamHC_t *streamHCPtr, int compressionLevel)
{
	if (lz4hc_init(streamHCPtr, compressionLevel))
		LZ4_setCompressionLevel(streamHCPtr, compressionLevel);
}
EXPORT_SYMBOL(LZ4_resetStreamHC);

int LZ4_loadDictHC(LZ4_streamHC_t *streamHCPtr, const char *dictionary,
		   int dictSize)
{
	return __lz4_loadDictHC(streamHCPtr, dictionary, dictSize);
}
EXPORT_SYMBOL(LZ4_loadDictHC);

int LZ4_compress_HC_continue(LZ4_streamHC_t *streamHCPtr, const char *src,
			     char *dst, int srcSize, int maxDstSize)
{
	return __lz4_compress_HC_continue(streamHCPtr, src, dst, srcSize,
					  maxDstSize);
}
EXPORT_SYMBOL(LZ4_compress_HC_continue);

int LZ4_saveDictHC(LZ4_streamHC_t *streamHCPtr, char *safeBuffer,
		   int maxDictSize)
{
	return __lz4_saveDictHC(streamHCPtr, safeBuffer, maxDictSize);
}
EXPORT_SYMBOL(LZ4_saveDictHC);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("LZ4 HC compressor");
