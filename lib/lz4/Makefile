# SPDX-License-Identifier: GPL-2.0-only
ccflags-y += -O3

# Headers used by the vendored sources under -nostdinc.
ccflags-y += -I$(src)/freestanding

# lz4hc.c includes the common definitions, including unused decoder tables.
CFLAGS_lz4hc_compress.o += $(call cc-disable-warning, unused-const-variable)

obj-$(CONFIG_LZ4_COMPRESS) += lz4_compress.o
obj-$(CONFIG_LZ4HC_COMPRESS) += lz4hc_compress.o

ifeq ($(CONFIG_ARM64)$(CONFIG_KERNEL_MODE_NEON)$(CONFIG_CPU_BIG_ENDIAN),yy)
obj-$(CONFIG_LZ4_DECOMPRESS) += lz4_decompress_arm64.o
lz4_decompress_arm64-y := lz4_decompress.o lz4armv8/lz4accel.o \
			  lz4armv8/lz4armv8.o
else
obj-$(CONFIG_LZ4_DECOMPRESS) += lz4_decompress.o
endif
