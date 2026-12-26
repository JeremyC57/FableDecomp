// CCompressorZlib::CompressStream(void* dest, unsigned long destSize) -- lazily deflateInit the stream at level 9, point the output at the caller's buffer, run deflate() with no flush and return the bytes produced
// Leaf: ?CompressStream@CCompressorZlib_Retail@@QAEKPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3A7F0, length 80 bytes.
// Callees: z_deflateInit_ @ 0x00C021C0 (the deflateInit(strm, level) macro: version string "1.2.1" at
// 0x0129CFE0, sizeof(z_stream) = 56), z_deflate @ 0x00C006A0 (flush = Z_NO_FLUSH); both __cdecl with the
// results dropped (`add esp,N`). Retail layout (engine/CCompressorZlib.h minus 4: the base's vector is
// 12 bytes in the shipped binary): z_stream at +0x1c (next_out +0x28, avail_out +0x2c), ZlibInitialised
// +0x54, Compressing +0x55. The two flags are set from one `mov al,1`; the bytes produced are
// destSize - avail_out, with destSize kept in edi across the call.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_STREAM_OUTPUT
#include "engine/CCompressorZlib.h"

extern "C" int __cdecl z_deflateInit_(z_stream_s* strm, int level, const char* version, int stream_size);   // 0x00C021C0
extern "C" int __cdecl z_deflate(z_stream_s* strm, int flush);                                            // 0x00C006A0
#define ZLIB_VERSION "1.2.1"
#define deflateInit(strm, level) z_deflateInit_((strm), (level), ZLIB_VERSION, sizeof(z_stream_s))

unsigned long CCompressorZlib::CompressStream(void* dest, unsigned long destSize)
{
    if (!ZlibInitialised) {
        deflateInit(&Stream, 9);
        ZlibInitialised = true;
        Compressing = true;
    }
    Stream.next_out = (unsigned char*)dest;
    Stream.avail_out = destSize;
    z_deflate(&Stream, 0);
    return destSize - Stream.avail_out;
}