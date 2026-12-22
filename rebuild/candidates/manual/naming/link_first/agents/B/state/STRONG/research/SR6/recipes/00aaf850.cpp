// Leaf: ?ReadFromFile@C3DAnimFileSequenceChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READMATRIX3X4
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_ADDMATRIX
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_CLEARMATRICES
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CMatrix3x4.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DAnimFileSequenceChunk.h"
void C3DAnimFileSequenceChunk::ReadFromFile(CDataInputStream& in, unsigned long chunkSize, CChunkedFileLoader& loader)
{
    unsigned long end = in.GetPosition() + chunkSize;
    BoneIndex = in.ReadSLONG();
    ParentIndex = in.ReadSLONG();
    BoneName = in.ReadNullTerminatedString();
    SamplesPerSecond = in.ReadFloat();
    ClearMatrices(0);
    unsigned long count = in.ReadULONG();
    for (unsigned long i = 0; i < count; ++i) {
        CMatrix3x4 matrix = in.ReadMatrix3x4();
        Matrices.push_back(matrix);
    }
    BoneType = (EBoneType)0;
    if (in.GetPosition() < end)
        BoneType = (EBoneType)in.ReadUBYTE();
    if (in.GetPosition() < end)
        CChunkedFileSuperChunk::ReadFromFile(in, end - in.GetPosition(), loader);
}
