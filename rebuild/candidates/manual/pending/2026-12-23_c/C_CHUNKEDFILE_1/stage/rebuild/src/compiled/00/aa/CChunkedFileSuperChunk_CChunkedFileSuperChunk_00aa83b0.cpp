// CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk&) -- the private copy constructor: an empty super chunk of the
//   same chunk type; the sub-chunks and registered types of the source are not copied
// Leaf: ??0CChunkedFileSuperChunk@@AAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA83B0, length 70 bytes.
// Name: FableWin.pdb. The body reads its argument at +4, which is ChunkType of another chunk, and hands it to the base constructor
//   CChunkedFileChunk(const char*), expanded here (its own copy is 0x00AA7590). Was CChunkedFileSuperChunk_Retail(const SChunkInfo&).
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0. Vtables: 0x0129E474 = CChunkedFileChunk, 0x0129E4F0 =
//   CChunkedFileSuperChunk. SubChunks +0x10, RegisteredSubChunkTypes +0x1c (12-byte arrays), CurrentChunkIndex +0x28 (left uninitialised).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK_GETCHUNKTYPE
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#include <string.h>
#include "engine/CChunkedFileSuperChunk.h"

// The base constructor (its own copy is 0x00AA7590) and the empty destructor (0x00AA75C0) are expanded in retail.
inline CChunkedFileChunk::CChunkedFileChunk(const char* type) : Parent(0)
{
    memset(ChunkType, 0, sizeof(ChunkType));
    memcpy(ChunkType, type, 4);
}
inline CChunkedFileChunk::~CChunkedFileChunk() { }

CChunkedFileSuperChunk::CChunkedFileSuperChunk(const CChunkedFileSuperChunk& other)
    : CChunkedFileChunk(other.GetChunkType())
{
}
