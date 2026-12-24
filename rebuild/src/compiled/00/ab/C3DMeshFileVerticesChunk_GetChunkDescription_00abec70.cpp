// C3DMeshFileVerticesChunk::GetChunkDescription() const: "Vertex List"
// Leaf: ?GetChunkDescription@C3DMeshFileVerticesChunk@@UBE?BVCCharString@@XZ
// Name: Ego_r.pdb and FableWin.pdb; slot 1 of the class table 0x0129ECF8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABEC70.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#include "fable_string.h"
#include "engine/C3DMeshFileVerticesChunk.h"

const CCharString C3DMeshFileVerticesChunk::GetChunkDescription() const
{
    return CCharString("Vertex List", -1);
}
