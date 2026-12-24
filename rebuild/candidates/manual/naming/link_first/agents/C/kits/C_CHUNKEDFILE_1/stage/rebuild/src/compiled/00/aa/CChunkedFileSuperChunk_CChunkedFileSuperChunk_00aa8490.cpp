// CChunkedFileSuperChunk::~CChunkedFileSuperChunk() -- own vtable, RemoveAllSubChunks(), destroy and free both CArray<CCountedPointer<CChunkedFileChunk>> members, then the inlined empty ~CChunkedFileChunk and ~CBaseClassNonCopyable
// Leaf: ??1CChunkedFileSuperChunk@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA8490, length 95 bytes (+ int3 padding).
// Callees: CChunkedFileSuperChunk::RemoveAllSubChunks @ 0x00AA8400, _Destroy_range(first, last, tag&)
// @ 0x00AA9140 (`__fastcall`, releases each counted pointer; the by-reference tag is a 1-byte
// temporary homed in the high byte of the frame slot: `lea eax,[esp+7]`), free @ 0x00BFEA14 (x2,
// null-tested), CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300 (manifest label "CBase").
// Vtables: 0x0129E4F0 = CChunkedFileSuperChunk (stored first), 0x0129E474 = CChunkedFileChunk (the store of the expanded empty base
//   destructor). SubChunks +0x10, RegisteredSubChunkTypes +0x1c, destroyed in reverse order.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_SUBCHUNKS_TYPED
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS
#include "engine/CChunkedFileSuperChunk.h"

inline CChunkedFileChunk::~CChunkedFileChunk() { }   // expanded in retail; its own copy is 0x00AA75C0

CChunkedFileSuperChunk::~CChunkedFileSuperChunk()
{
    RemoveAllSubChunks();
}
