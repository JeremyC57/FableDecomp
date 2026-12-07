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
//   ?Free@CCompressorZlib@@CAXPAX0@Z (0x00A3AA00) through the header's add-only FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS.
// Respell (agent BEH56, 2026-12-07; ruling R55-4): the row-local descriptive struct ?g_staticInflate@@3USStaticInflateState@@A is split
//   into the Ego_d private statics (one PDB) ?InflateStream@CCompressorZlib@@0Uz_stream_s@@A (0x013D27EC) and
//   ?InflateInitialised@CCompressorZlib@@0_NA (0x013D2824, the former +0x38 field), declared by the header's add-only
//   FABLE_RETAIL_CCOMPRESSORZLIB_INFLATE_STATICS. Every retail reference to 0x013D27EC..0x013D2824 is in this function.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS
#define FABLE_RETAIL_CCOMPRESSORZLIB_INFLATE_STATICS
#include "engine/CCompressorZlib.h"

#define ZLIB_VERSION "1.2.1"
#define Z_FINISH 4
extern "C" int __cdecl z_inflateInit_(z_stream_s* strm, const char* version, int stream_size);   // 0x00C02310
extern "C" int __cdecl z_inflateReset(z_stream_s* strm);                                             // 0x00C021F0
extern "C" int __cdecl z_inflate(z_stream_s* strm, int flush);                                       // 0x00C02470
#define inflateInit(strm) z_inflateInit_((strm), ZLIB_VERSION, sizeof(z_stream_s))

unsigned long CCompressorZlib::InternalDecompress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize)
{
    if (sourceSize == 0)
        return 0;
    InflateStream.next_in = (unsigned char*)source;
    InflateStream.avail_in = sourceSize;
    InflateStream.next_out = (unsigned char*)dest;
    InflateStream.avail_out = destSize;
    if (!InflateInitialised) {
        InflateStream.zalloc = Alloc;
        InflateStream.zfree = Free;
        inflateInit(&InflateStream);
        InflateInitialised = true;
    } else {
        z_inflateReset(&InflateStream);
    }
    z_inflate(&InflateStream, Z_FINISH);
    return InflateStream.total_out;
}
