/*
 * Decompression libraries, opened when something compressed is met
 */
#ifndef HTLATE_H
#define HTLATE_H

#include <dlfcn.h>

#ifdef __cplusplus
extern "C" {
#endif
/*
 * Whether the library is there: each opens it if it isn't open.  If not,
 * dlerror() says why.
 */
    extern BOOL HTLateBzip2(void);
    extern BOOL HTLateBrotli(void);
    extern BOOL HTLateZstd(void);

/* Says in the program, in a section .note.dlopen, what the library is for:
   https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define LATE_NOTE(feature, description, soname) \
    LATE_NOTE_(feature, "[{\"feature\":\"" #feature "\"," \
	       "\"description\":\"" description "\"," \
	       "\"priority\":\"recommended\",\"soname\":[\"" soname "\"]}]")
#define LATE_NOTE_(feature, json_) \
    static const struct { \
	unsigned int namesz, descsz, type; \
	char vendor[4]; \
	char json[sizeof(json_)]; \
    } late_note_##feature \
    __attribute__((used, aligned(4), section(".note.dlopen"))) = { \
	4, sizeof(json_), 0x407c0c0a, "FDO", json_ \
    };

/* The libraries' functions, in HTLate.c */
#ifdef BZ_OK
#define BZIP2_FUNCTIONS(F) F(BZ2_bzopen) F(BZ2_bzread) F(BZ2_bzerror) \
    F(BZ2_bzclose)
#endif
#ifdef BROTLI_DEC_DECODE_H_
#define BROTLI_FUNCTIONS(F) F(BrotliDecoderDecompress)
#endif
#ifdef ZSTD_VERSION_NUMBER
#define ZSTD_FUNCTIONS(F) F(ZSTD_createDStream) F(ZSTD_initDStream) \
    F(ZSTD_freeDStream) F(ZSTD_decompressStream) F(ZSTD_isError) \
    F(ZSTD_DStreamInSize) F(ZSTD_DStreamOutSize)
#endif
#define LATE_EXTERN(f) extern __typeof__(f) *late_##f;
#ifdef BZIP2_FUNCTIONS
    BZIP2_FUNCTIONS(LATE_EXTERN)
#define BZ2_bzopen (*late_BZ2_bzopen)
#define BZ2_bzread (*late_BZ2_bzread)
#define BZ2_bzerror (*late_BZ2_bzerror)
#define BZ2_bzclose (*late_BZ2_bzclose)
#endif
#ifdef BROTLI_FUNCTIONS
    BROTLI_FUNCTIONS(LATE_EXTERN)
#define BrotliDecoderDecompress (*late_BrotliDecoderDecompress)
#endif
#ifdef ZSTD_FUNCTIONS
    ZSTD_FUNCTIONS(LATE_EXTERN)
#define ZSTD_createDStream (*late_ZSTD_createDStream)
#define ZSTD_initDStream (*late_ZSTD_initDStream)
#define ZSTD_freeDStream (*late_ZSTD_freeDStream)
#define ZSTD_decompressStream (*late_ZSTD_decompressStream)
#define ZSTD_isError (*late_ZSTD_isError)
#define ZSTD_DStreamInSize (*late_ZSTD_DStreamInSize)
#define ZSTD_DStreamOutSize (*late_ZSTD_DStreamOutSize)
#endif
#ifdef __cplusplus
}
#endif
#endif				/* HTLATE_H */
