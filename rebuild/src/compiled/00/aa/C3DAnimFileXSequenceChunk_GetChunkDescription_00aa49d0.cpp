// C3DAnimFileXSequenceChunk::GetChunkDescription() const -- the chunk's description text, by value
// Leaf: ?GetChunkDescription@C3DAnimFileXSequenceChunk@@UBE?BVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA49D0, `ret 4` (hidden return buffer). Slot 1 of the class table 0x0129E194 (rtti-vtables.tsv).
// Name: Ego_r.pdb + FableWin.pdb. Callee: CCharString::CCharString(const char*, long) @ 0x0099EBF0.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DANIMFILEXSEQUENCECHUNK
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DAnimFileXSequenceChunk.h"

const CCharString C3DAnimFileXSequenceChunk::GetChunkDescription() const
{
    return CCharString("Compressed Animation Sequence", -1);
}
