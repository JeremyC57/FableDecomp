// CCompressorZlib::Compress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize, CCompressionInfo& info) -- write the 13-byte block header ("1PMC", sizes, method 6) and deflate the source behind it; report the sizes through info
// Leaf: ?Compress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3AC40, 127 bytes (128 with padding). Vtable 0x01245974 slot 5.
// Callees: CCompressorZlib::InternalCompress(const void*, ulong, void*, ulong) 0x00A3AA40 (the deflate
//          worker; returns the compressed byte count).
//
// Shape: the block header is the packed 13-byte record the landed Decompress (0x00A3ABE0) reads: tag
// 0x434D5031, UncompressedSize +4, CompressedSize +8, method byte +0xc (6). An empty source writes a
// header-only block (compressed size 13) and copies the header's info to the caller; otherwise the
// header is filled (CompressedSize provisionally = the source size), the payload is deflated into
// dest + 13 / destSize - 13, CompressedSize becomes the result + 13 and the info is reported.
// The info words are written from the values (VC does not forward the header stores through the
// possibly-aliasing pointer), in retail's order: compressed size first on the header-only path.
// `sourceSize <= 0` on the unsigned size gives retail's `test ; ja` (an `== 0` test emits `jne`).

// Port (wfr3 C02, 2026-12-01): the row-local CCompressorZlib_Retail stand-in replaced by the retail engine/CCompressorZlib.h
// (FABLE_RETAIL_CACOMPRESSOR / FABLE_RETAIL_CCOMPRESSORZLIB, the const-input Compress is slot 5; InternalCompress through
// FABLE_RETAIL_CCOMPRESSORZLIB_NATIVE_BUFFER_PASS27, as 0x009AE390), so the callee binds the 0x00A3AA40 self-row symbol
// ?InternalCompress@CCompressorZlib@@QAEKPBXKPAXK@Z and the row its own Ego_r.pdb spelling. CCompressionInfo has no engine header.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CCOMPRESSORZLIB_NATIVE_BUFFER_PASS27
#include "engine/CCompressorZlib.h"

#pragma pack(push, 1)
class CCompressionInfo {                                        // 9 bytes, packed
public:
    unsigned long UncompressedSize;                             // +0x00
    unsigned long CompressedSize;                               // +0x04
    unsigned char Method;                                       // +0x08
};
struct SCompressedBlock {                                       // the 13-byte header; the deflate payload follows
    unsigned long    Tag;                                       // +0x00
    CCompressionInfo Info;                                      // +0x04
};
#pragma pack(pop)

FABLE_STATIC_ASSERT(sizeof(SCompressedBlock) == 13);

const unsigned long kCompressedBlockTag = 0x434D5031;           // "1PMC"
const unsigned char kZlibMethod = 6;


void CCompressorZlib::Compress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize, CCompressionInfo& info)
{
    SCompressedBlock* block = (SCompressedBlock*)dest;
    if (sourceSize <= 0) {
        block->Tag = kCompressedBlockTag;
        block->Info.UncompressedSize = 0;
        block->Info.CompressedSize = sizeof(SCompressedBlock);
        block->Info.Method = kZlibMethod;
        info.CompressedSize = sizeof(SCompressedBlock);
        info.UncompressedSize = 0;
        info.Method = kZlibMethod;
        return;
    }
    block->Tag = kCompressedBlockTag;
    block->Info.UncompressedSize = sourceSize;
    block->Info.CompressedSize = sourceSize;
    block->Info.Method = kZlibMethod;
    unsigned long compressedSize = InternalCompress(source, sourceSize, block + 1, destSize - sizeof(SCompressedBlock)) + sizeof(SCompressedBlock);
    block->Info.CompressedSize = compressedSize;
    info.UncompressedSize = sourceSize;
    info.CompressedSize = compressedSize;
    info.Method = kZlibMethod;
}