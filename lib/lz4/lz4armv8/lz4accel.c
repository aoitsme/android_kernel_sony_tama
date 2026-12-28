#include <linux/cache.h>
#include <linux/linkage.h>
#include <linux/smp.h>
#include <asm/cputype.h>
#include <asm/neon.h>
#include <asm/simd.h>

#include "lz4accel.h"

/* Allow for the assembly's wide reads and writes at the buffer ends. */
#define LZ4_FAST_MARGIN 128

asmlinkage int _lz4_decompress_asm(u8 **dst_ptr, u8 *dst_begin, u8 *dst_end,
				  const u8 **src_ptr, const u8 *src_end,
				  bool dip);
asmlinkage int _lz4_decompress_asm_noprfm(u8 **dst_ptr, u8 *dst_begin,
					 u8 *dst_end, const u8 **src_ptr,
					 const u8 *src_end, bool dip);

#ifdef CONFIG_CFI_CLANG
static inline int
__cfi_lz4_decompress_asm(uint8_t **dst_ptr, uint8_t *dst_begin,
			 uint8_t *dst_end, const uint8_t **src_ptr,
			 const uint8_t *src_end, bool dip)
{
	return _lz4_decompress_asm(dst_ptr, dst_begin, dst_end,
				   src_ptr, src_end, dip);
}

static inline int
__cfi_lz4_decompress_asm_noprfm(uint8_t **dst_ptr, uint8_t *dst_begin,
				uint8_t *dst_end, const uint8_t **src_ptr,
				const uint8_t *src_end, bool dip)
{
	return _lz4_decompress_asm_noprfm(dst_ptr, dst_begin, dst_end,
					  src_ptr, src_end, dip);
}

#define _lz4_decompress_asm		__cfi_lz4_decompress_asm
#define _lz4_decompress_asm_noprfm	__cfi_lz4_decompress_asm_noprfm
#endif

static int lz4_decompress_asm_select(u8 **dst_ptr, u8 *dst_begin, u8 *dst_end,
				     const u8 **src_ptr, const u8 *src_end,
				     bool dip);

typedef int (*lz4_decompress_asm_fn_t)(u8 **dst_ptr, u8 *dst_begin, u8 *dst_end,
				       const u8 **src_ptr, const u8 *src_end,
				       bool dip);

static lz4_decompress_asm_fn_t lz4_decompress_asm_fn[NR_CPUS] __read_mostly = {
	[0 ... NR_CPUS - 1] = lz4_decompress_asm_select,
};

static int lz4_decompress_asm_select(u8 **dst_ptr, u8 *dst_begin, u8 *dst_end,
				     const u8 **src_ptr, const u8 *src_end,
				     bool dip)
{
	unsigned int cpu = smp_processor_id();
	lz4_decompress_asm_fn_t fn = _lz4_decompress_asm;

	if (read_cpuid_part_number() == ARM_CPU_PART_CORTEX_A53)
		fn = _lz4_decompress_asm_noprfm;
	lz4_decompress_asm_fn[cpu] = fn;
	return fn(dst_ptr, dst_begin, dst_end, src_ptr, src_end, dip);
}

int lz4_decompress_arm64(const char *src, char *dst, int src_size,
			 int dst_size, int *consumed)
{
	const u8 *src_ptr = (const u8 *)src;
	u8 *dst_ptr = (u8 *)dst;
	uintptr_t input = (uintptr_t)src, output = (uintptr_t)dst;
	int ret;

	if (!src || !dst || src_size <= LZ4_FAST_MARGIN ||
	    dst_size <= LZ4_FAST_MARGIN || !may_use_simd())
		return 0;

	/* Skip overlapping buffers: assembly can write past a sequence. */
	if (input < output ? output - input < src_size :
			     input - output < dst_size)
		return 0;

	kernel_neon_begin();
	ret = lz4_decompress_asm_fn[smp_processor_id()](&dst_ptr, (u8 *)dst,
			(u8 *)dst + dst_size - LZ4_FAST_MARGIN, &src_ptr,
			(const u8 *)src + src_size - LZ4_FAST_MARGIN, false);
	kernel_neon_end();
	if (ret || src_ptr == (const u8 *)src || dst_ptr == (u8 *)dst)
		return 0;

	*consumed = src_ptr - (const u8 *)src;
	return dst_ptr - (u8 *)dst;
}
