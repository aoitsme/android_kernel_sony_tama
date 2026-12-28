/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __LZ4_ACCEL_H__
#define __LZ4_ACCEL_H__

#if defined(CONFIG_ARM64) && defined(CONFIG_KERNEL_MODE_NEON) && \
	!defined(CONFIG_CPU_BIG_ENDIAN)
/*
 * Decode a prefix of a block with no dictionary. Return bytes produced and
 * set *consumed at a sequence boundary, or return 0 to use the C decoder.
 */
int lz4_decompress_arm64(const char *src, char *dst, int src_size,
			 int dst_size, int *consumed);
#else
static inline int lz4_decompress_arm64(const char *src, char *dst, int src_size,
				       int dst_size, int *consumed)
{
	return 0;
}
#endif

#endif /* __LZ4_ACCEL_H__ */
