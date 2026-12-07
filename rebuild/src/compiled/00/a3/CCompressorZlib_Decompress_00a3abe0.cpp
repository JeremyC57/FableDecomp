// CCompressorZlib::Decompress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize, CCompressionInfo& info) -- inflate the payload that follows the 13-byte block header (unless the block is header-only) and report the header's sizes and method
// Leaf: ?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3ABE0, length 87 bytes (+ int3 padding).
// Callees: CCompressorZlib::InternalDecompress(const void*, ulong, void*, ulong) @ 0x00A3AB00 (payload
// = block + 13, payload size = blockSize - 13). Slot 7 (+0x1c) of vtable 0x01245974 = CCompressorZlib
// (rtti-vtables.tsv); the 4-argument front end @ 0x00A3A950 calls it through that slot.
// The block header is 13 packed bytes: a 4-byte tag, UncompressedSize +4, CompressedSize +8 and a
// flag byte +0xc; the info written back (+4, +8, +0xc in the retail store order: compressed size,
// uncompressed size, flag) is the same 9-byte triple. The `blockSize == 13` test is folded into the
// payload-size subtraction (`sub eax,0Dh ; jne`, the difference reused as the InternalDecompress size):
// the header-only case reports the info and returns early (its own copy of the three stores, no esi
// save), the other inflates then reports.
// Port + respell (agent BEH54, 2026-12-07; landing beh53 ruling 5 / DERIVED_skipped_bad_vftable.tsv): was a member of the made-up
//   CCompressorZlib_Retail (`?Decompress@CCompressorZlib_Retail@@UAEXPBUSCompressedBlock@@KPAXKPAUSCompressedBlockInfo@@@Z`, slot 7 of a
//   v00..v06 padding vtable) calling the made-up ?InternalDecompress@CCompressorZlib_Retail@@QAEKPBXKPAXK@Z. Now the member on
//   engine/CCompressorZlib.h at the PDB spelling ?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z (Ego_r 0x00B95A30 +
//   FableWin), slot 7 of ??_7CCompressorZlib@@6B@ (0x01245974 + 0x1C), calling the PDB ?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z
//   (0x00A3AB00, bound). The block header and CCompressionInfo are the landed sibling Compress 0x00A3AC40's model (CCompressionInfo has no
//   engine header).
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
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

void CCompressorZlib::Decompress(const void* source, unsigned long sourceSize, void* dest, unsigned long destSize, CCompressionInfo& info)
{
    const SCompressedBlock* block = (const SCompressedBlock*)source;
    sourceSize -= sizeof(SCompressedBlock);                     // the payload size, updated in the parameter's own slot
    if (sourceSize == 0) {                                      // header-only block: nothing to inflate
        info.CompressedSize = block->Info.CompressedSize;
        info.UncompressedSize = block->Info.UncompressedSize;
        info.Method = block->Info.Method;
        return;
    }
    InternalDecompress(block + 1, sourceSize, dest, destSize);
    info.CompressedSize = block->Info.CompressedSize;
    info.UncompressedSize = block->Info.UncompressedSize;
    info.Method = block->Info.Method;
}
