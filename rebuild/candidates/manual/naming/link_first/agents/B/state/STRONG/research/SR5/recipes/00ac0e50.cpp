// C3DMeshFileMaterialChunk::FindFirstMap() const -- the const first sub-chunk of type "MMAP" (C3DMeshFileMapChunk) as a counted pointer: FindFirstSubChunkOfType's by-value result static-cast into a fresh pointer, returned by value
// Leaf: ?FindFirstMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_METHODS
#define FABLE_RETAIL_C3DMESHFILEMAPCHUNK_STATICCHUNKTYPE
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_FINDMAP_BODY
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXT_CONST
#include "engine/C3DMeshFileMapChunk.h"
#include "engine/C3DMeshFileMaterialChunk.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's C3DMeshFileMaterialChunk::FindFirstMap so this object emits it out of
// line as a pick-any COMDAT (retail 0x00AC0E50 is that out-of-line copy). Internal to this TU; never called.
CCountedPointer<const C3DMeshFileMapChunk> (C3DMeshFileMaterialChunk::* ReferenceFindFirstMap())() const
{
    return &C3DMeshFileMaterialChunk::FindFirstMap;
}
}
