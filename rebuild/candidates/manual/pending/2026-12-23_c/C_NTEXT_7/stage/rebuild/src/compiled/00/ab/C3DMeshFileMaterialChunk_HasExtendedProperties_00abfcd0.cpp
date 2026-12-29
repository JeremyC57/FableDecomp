// C3DMeshFileMaterialChunk::HasExtendedProperties() const -- true when the material has a sub-chunk of type "MTLE"
// Leaf: ?HasExtendedProperties@C3DMeshFileMaterialChunk@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ABFCD0, 19 bytes. Callee: CChunkedFileSuperChunk::CountSubChunksOfType(const char*) const 0x00AA7EA0
// (?CountSubChunksOfType@CChunkedFileSuperChunk@@QBEKPBD@Z); the literal is the pooled one at 0x0129EDCC.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK
#define FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_HASEXTENDEDPROPERTIES_DECL
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER                    // declares CountSubChunksOfType
#include "engine/C3DMeshFileMaterialChunk.h"

bool C3DMeshFileMaterialChunk::HasExtendedProperties() const
{
    return CountSubChunksOfType("MTLE") > 0;
}
