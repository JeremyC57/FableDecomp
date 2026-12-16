// CChunkedFileChunk::GetChunkDescription() const -- the base chunk's description, "Unknown chunk type", built through CCharString(const char*, long)
// Leaf: ?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA75D0 (literal 0x0129E4A0); vftable 0x0129E474 slot 1 (retail RTTI .?AVCChunkedFileChunk@@; also
//   slot 1 of CChunkedFileRawDataChunk 0x0129E4B8, CChunkedFileSuperChunk 0x0129E4F0 and the chunk classes that inherit it).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetChunkDescription@CChunkedFileChunk@@UBE?BVCCharString@@XZ (Ego_r + FableWin
//   name sets; the slot-1 virtual of engine/CChunkedFileChunk.h under FABLE_RETAIL_CCHUNKEDFILECHUNK, preamble of the landed
//   0x00A99E30). Was the row-local subclass CChunkedFileChunk_Methods with a local CCharString model; the body is unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#include "engine/CChunkedFileChunk.h"

const CCharString CChunkedFileChunk::GetChunkDescription() const
{
    return CCharString("Unknown chunk type", -1);
}
