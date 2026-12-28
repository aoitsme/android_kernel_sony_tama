// SPDX-License-Identifier: GPL-2.0-only OR BSD-2-Clause
/*
 * Copyright (C) 2011 - 2016, Yann Collet.
 * Copyright (C) 2016, Sven Schmidt <4sschmid@informatik.uni-hamburg.de>
 * Copyright (c) 2026 Samsung Electronics Co., Ltd.
 * Author: Michal Wilczynski <m.wilczynski@samsung.com>
 *
 * LZ4 decompressor -- kernel entry points
 *
 * Use the vendored decoder, with an optional ARM64 fast path for blocks
 * without a dictionary. The pre-boot decompressor defines STATIC and only
 * needs the upstream bounded block decoder.
 */

#include "lz4_deps.h"
#include "upstream/lz4.c"

#include "lz4_kernel_api.h"

#ifndef STATIC
#include <linux/errno.h>
#include <linux/export.h>
#include <linux/module.h>

#include "lz4armv8/lz4accel.h"

static_assert(sizeof(LZ4_streamDecode_t) == LZ4_STREAMDECODE_MINSIZE);
static_assert(LZ4_STREAMDECODE_MINSIZE == LZ4_MEM_DECOMPRESS);

int LZ4_decompress_safe(const char *source, char *dest, int compressedSize,
			int maxDecompressedSize)
{
	int consumed, prefix, ret;

	prefix = lz4_decompress_arm64(source, dest, compressedSize,
				      maxDecompressedSize, &consumed);
	if (prefix > 0) {
		/* Resume at the next sequence, with the prefix as history. */
		ret = __lz4_decompress_safe_usingDict(source + consumed,
				dest + prefix, compressedSize - consumed,
				maxDecompressedSize - prefix, dest, prefix);
		return ret < 0 ? ret : prefix + ret;
	}

	return __lz4_decompress_safe(source, dest, compressedSize,
				     maxDecompressedSize);
}
EXPORT_SYMBOL(LZ4_decompress_safe);

int LZ4_decompress_safe_partial(const char *source, char *dest,
				int compressedSize, int targetOutputSize,
				int maxDecompressedSize)
{
	return __lz4_decompress_safe_partial(source, dest, compressedSize,
					     targetOutputSize,
					     maxDecompressedSize);
}
EXPORT_SYMBOL(LZ4_decompress_safe_partial);

int LZ4_setStreamDecode(LZ4_streamDecode_t *LZ4_streamDecode,
			const char *dictionary, int dictSize)
{
	if (dictSize < 0 || (dictSize && !dictionary))
		return 0;

	return __lz4_setStreamDecode(LZ4_streamDecode, dictionary, dictSize);
}
EXPORT_SYMBOL(LZ4_setStreamDecode);

int LZ4_decompress_safe_continue(LZ4_streamDecode_t *streamDecode,
				 const char *source, char *dest,
				 int compressedSize, int maxDecompressedSize)
{
	LZ4_streamDecode_t_internal *stream = &streamDecode->internal_donotuse;
	int ret;

	if (!stream->prefixSize) {
		/* The first block has no history. */
		ret = LZ4_decompress_safe(source, dest, compressedSize,
					  maxDecompressedSize);
		if (ret > 0)
			__lz4_setStreamDecode(streamDecode, dest, ret);
		return ret;
	}

	return __lz4_decompress_safe_continue(streamDecode, source, dest,
					      compressedSize,
					      maxDecompressedSize);
}
EXPORT_SYMBOL(LZ4_decompress_safe_continue);

int LZ4_decompress_safe_usingDict(const char *source, char *dest,
				  int compressedSize, int maxDecompressedSize,
				  const char *dictStart, int dictSize)
{
	if (dictSize < 0 || (dictSize && !dictStart))
		return -EINVAL;

	/* Keep the C path for callers such as EROFS with aliased mappings. */
	return __lz4_decompress_safe_usingDict(source, dest, compressedSize,
					       maxDecompressedSize, dictStart,
					       dictSize);
}
EXPORT_SYMBOL(LZ4_decompress_safe_usingDict);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("LZ4 decompressor");
#endif /* !STATIC */
