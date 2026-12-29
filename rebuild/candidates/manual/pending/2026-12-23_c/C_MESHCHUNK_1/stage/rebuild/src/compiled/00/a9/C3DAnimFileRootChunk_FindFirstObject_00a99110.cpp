// C3DAnimFileRootChunk::FindFirstObject() const -- the first "AOBJ" child as a counted pointer, null when there is none
// Leaf: ?FindFirstObject@C3DAnimFileRootChunk@@QBE?AV?$CCountedPointer@$$CBVC3DAnimFileObjectChunk@@@@XZ
// Retail: Fable.exe @ 0x00A99110; lib_3d_anim_file.cpp lines 259 to 263 (FableWin.pdb).
// This file holds 2 functions of lib_3d_anim_file.cpp in the order of their source lines:
//   0x00A99610 lines 210 to 217 C3DAnimFileRootChunk::GetNonLoopingDuration() const
//   0x00A99110 lines 259 to 263 C3DAnimFileRootChunk::FindFirstObject() const
// FindFirstObject stands below GetNonLoopingDuration, which calls it. The first object and its first sequence are not tested for null,
// as in Fable.exe (0x00A99627, 0x00A99630): a file without them stops there.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DANIMFILEROOTCHUNK_DURATION
#define FABLE_RETAIL_C3DANIMFILEOBJECTCHUNK_FINDFIRST
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_ADDMATRIX
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_GETTERS
#include "engine/C3DAnimFileObjectChunk.h"
#include "engine/C3DAnimFileRootChunk.h"
#include "engine/C3DAnimFileSequenceChunk.h"

float C3DAnimFileRootChunk::GetNonLoopingDuration() const
{
    CCountedPointer<const C3DAnimFileObjectChunk> object = FindFirstObject();
    CCountedPointer<const C3DAnimFileSequenceChunk> sequence = object->FindFirstSequence();
    float duration = ((float)sequence->GetMatrixCount() - 1.0f) / sequence->GetSamplesPerSecond();
    return duration;
}

CCountedPointer<const C3DAnimFileObjectChunk> C3DAnimFileRootChunk::FindFirstObject() const
{
    CCountedPointer<const C3DAnimFileObjectChunk> chunk;
    chunk.SetStaticCast(FindFirstSubChunkOfType(C3DAnimFileObjectChunk::GetStaticChunkType()));
    return chunk;
}
