// C3DMeshFileMaterialChunk::FindNextMap(const CCountedPointer<const C3DMeshFileMapChunk>& previous) const -- the const next C3DMeshFileMapChunk after `previous` (same chunk type) as a counted pointer: `previous` converted to a CCountedPointer<const CChunkedFileChunk> temporary, FindNextSubChunkOfType's by-value result static-cast into a fresh pointer, returned by value
// Leaf: ?FindNextMap@C3DMeshFileMaterialChunk@@QBE?AV?$CCountedPointer@$$CBVC3DMeshFileMapChunk@@@@ABV2@@Z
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
// Fidelity: scaffolding, not retail: takes the address of the shared header's C3DMeshFileMaterialChunk::FindNextMap so this object emits it out of
// line as a pick-any COMDAT (retail 0x00AC0EE0 is that out-of-line copy). Internal to this TU; never called.
CCountedPointer<const C3DMeshFileMapChunk> (C3DMeshFileMaterialChunk::* ReferenceFindNextMap())(const CCountedPointer<const C3DMeshFileMapChunk>&) const
{
    return &C3DMeshFileMaterialChunk::FindNextMap;
}
}
