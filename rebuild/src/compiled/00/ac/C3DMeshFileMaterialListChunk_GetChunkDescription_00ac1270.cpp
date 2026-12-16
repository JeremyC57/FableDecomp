// C3DMeshFileMaterialListChunk::GetChunkDescription() const -- "Material List", built through CCharString(const char*, long)
// Leaf: ?GetChunkDescription@C3DMeshFileMaterialListChunk@@UBE?BVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AC1270 (literal 0x0129EE0C); vftable 0x0129EDE0 slot 1 (retail RTTI .?AVC3DMeshFileMaterialListChunk@@).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetChunkDescription@C3DMeshFileMaterialListChunk@@UBE?BVCCharString@@XZ (Ego_r +
//   FableWin name sets; the virtual of engine/C3DMeshFileMaterialListChunk.h under FABLE_RETAIL_C3DMESHFILEMATERIALLISTCHUNK, preamble of
//   the landed 0x00A99E30). Was the row-local subclass C3DMeshFileMaterialListChunk_Methods with a local CCharString model; the body is unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALLISTCHUNK
#include "engine/C3DMeshFileMaterialListChunk.h"

const CCharString C3DMeshFileMaterialListChunk::GetChunkDescription() const
{
    return CCharString("Material List", -1);
}
