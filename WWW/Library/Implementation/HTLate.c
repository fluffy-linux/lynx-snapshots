/*
 * Decompression libraries, opened when something compressed is met
 *
 * Most pages are sent with gzip or as they are: without these libraries a
 * page is asked for in another form, and a file compressed so can't be shown.
 */
#include <HTUtils.h>

#ifdef USE_BZLIB
#include <bzlib.h>
#endif
#ifdef USE_BROTLI
#include <brotli/decode.h>
#endif
#ifdef USE_ZSTD
#include <zstd.h>
#endif

#include <HTLate.h>

#define LATE_DEFINE(f) __typeof__(f) *late_##f;
#define LATE_GET(f) && (*(void **) &late_##f = dlsym(lib, #f)) != NULL

#define LATE_LIBRARY(function, feature, soname, F) \
    LATE_NOTE(feature, "Show what is compressed with " #feature, soname) \
    BOOL function(void) \
    { \
	static BOOL there = NO; \
	void *lib; \
	if (!there) \
	    there = (BOOL) ((lib = dlopen(soname, RTLD_NOW)) != NULL F(LATE_GET)); \
	return there; \
    }

#ifdef USE_BZLIB
#undef BZ2_bzopen
#undef BZ2_bzread
#undef BZ2_bzerror
#undef BZ2_bzclose
BZIP2_FUNCTIONS(LATE_DEFINE)
LATE_LIBRARY(HTLateBzip2, bzip2, "libbz2.so.1.0", BZIP2_FUNCTIONS)
#endif

#ifdef USE_BROTLI
#undef BrotliDecoderDecompress
BROTLI_FUNCTIONS(LATE_DEFINE)
LATE_LIBRARY(HTLateBrotli, brotli, "libbrotlidec.so.1", BROTLI_FUNCTIONS)
#endif

#ifdef USE_ZSTD
#undef ZSTD_createDStream
#undef ZSTD_initDStream
#undef ZSTD_freeDStream
#undef ZSTD_decompressStream
#undef ZSTD_isError
#undef ZSTD_DStreamInSize
#undef ZSTD_DStreamOutSize
ZSTD_FUNCTIONS(LATE_DEFINE)
LATE_LIBRARY(HTLateZstd, zstd, "libzstd.so.1", ZSTD_FUNCTIONS)
#endif
