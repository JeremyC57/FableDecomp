// CCompressorZlib::InternalDecompress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize) -- one-shot inflate of a whole block through the shared static stream (initialised once with the engine's allocators, reset afterwards); returns total_out
// Leaf: ?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3AB00, 139 bytes (144 with padding).
// Callees: z_inflateInit_ 0x00C02310 (version "1.2.1" at 0x0129CFE0, sizeof(z_stream) = 0x38),
//          z_inflateReset 0x00C021F0, z_inflate 0x00C02470 (flush = Z_FINISH).
// Globals: the static decompression state at 0x013D27EC: a z_stream (total_out 0x013D2800, zalloc
//          0x013D280C, zfree 0x013D2810) followed by its "initialised" byte at +0x38 (0x013D2824);
//          the allocator hooks 0x00A3A9C0 (overflow-checked malloc) and 0x00A3AA00.
//
// Shape: `this` is never read (ret 10h on a thiscall member, as Decompress 0x00A3ABE0 calls it). An empty source returns 0 straight
// from the tested register. The four stream fields are written before the first-use test; the first call installs the allocators and
// inflateInit()s, later calls inflateReset(); the single inflate(Z_FINISH) result is ignored and total_out returned.
// Port + respell (agent BEH55, 2026-12-07; BEH54 lead): was a member of the made-up row-local CCompressorZlib_Retail
//   (?InternalDecompress@CCompressorZlib_Retail@@QAEKPBXKPAXK@Z) calling the made-up free ZlibAlloc / ZlibFree. Now the member on
//   engine/CCompressorZlib.h at the PDB spelling ?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z (Ego_r 0x00B95950 + FableWin
//   0x031FB480; already bound to 0x00A3AB00), installing the PDB private statics ?Alloc@CCompressorZlib@@CAPAXPAXII@Z (0x00A3A9C0) and
//   ?Free@CCompressorZlib@@CAXPAX0@Z (0x00A3AA00) through the header's add-only FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS. The static
//   stream keeps its landed descriptive spelling g_staticInflate (Ego_d PUB32 has ?InflateStream@CCompressorZlib@@0Uz_stream_s@@A and
//   ?InflateInitialised@CCompressorZlib@@0_NA, one PDB with no address: a lead, RULINGS_NEEDED).
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS
#include "engine/CCompressorZlib.h"

#define ZLIB_VERSION "1.2.1"
#define Z_FINISH 4
extern "C" int __cdecl z_inflateInit_(z_stream_s* strm, const char* version, int stream_size);   // 0x00C02310
extern "C" int __cdecl z_inflateReset(z_stream_s* strm);                                             // 0x00C021F0
extern "C" int __cdecl z_inflate(z_stream_s* strm, int flush);                                       // 0x00C02470
#define inflateInit(strm) z_inflateInit_((strm), ZLIB_VERSION, sizeof(z_stream_s))

struct SStaticInflateState {
    z_stream_s Stream;                                          // 0x013D27EC
    bool       Initialised;                                     // 0x013D2824
};
extern SStaticInflateState g_staticInflate;                     // 0x013D27EC

unsigned long CCompressorZlib::InternalDecompress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize)
{
    if (sourceSize == 0)
        return 0;
    g_staticInflate.Stream.next_in = (unsigned char*)source;
    g_staticInflate.Stream.avail_in = sourceSize;
    g_staticInflate.Stream.next_out = (unsigned char*)dest;
    g_staticInflate.Stream.avail_out = destSize;
    if (!g_staticInflate.Initialised) {
        g_staticInflate.Stream.zalloc = Alloc;
        g_staticInflate.Stream.zfree = Free;
        inflateInit(&g_staticInflate.Stream);
        g_staticInflate.Initialised = true;
    } else {
        z_inflateReset(&g_staticInflate.Stream);
    }
    z_inflate(&g_staticInflate.Stream, Z_FINISH);
    return g_staticInflate.Stream.total_out;
}
