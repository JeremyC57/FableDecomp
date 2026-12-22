// C3DAnimFileSequenceChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&) -- read the bone indices, name, frame rate and keyframe matrices, the optional bone type, then the sub-chunks
// Leaf: ?ReadFromFile@C3DAnimFileSequenceChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAF850, length 657 bytes (virtual, chunk reader slot, ret 0Ch).
// Callees: CDataInputStream::GetPosition (vtable slot 2) x4, CDataInputStream::ReadNullTerminatedString (vtable slot 6,
//          hidden CCharString result), CCharString::operator= @ 0x0099EFB0, ~CCharString @ 0x0099EAE0,
//          CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0, CDataInputStream::ReadMatrix3x4 @ 0x00995340,
//          CArray<CMatrix3x4>::erase @ 0x00AAFD10, CArray<CMatrix3x4>::Reserve @ 0x00AAFD90,
//          CArray<CMatrix3x4>::InsertGrow @ 0x00AAFE50, CChunkedFileSuperChunk::ReadFromFile @ 0x00AA8830.
// Shape: the mirror of the landed WriteToFile 0x00AAF650. end = GetPosition() + chunkSize (kept in the chunkSize slot);
// BoneIndex, ParentIndex, BoneName, SamplesPerSecond; Matrices.Clear() (the inline erase(begin, end) + Reserve(0)
// pair of the landed 0x00AAF770); a counted loop of push_back(ReadMatrix3x4()) (the push_back of the landed
// 0x00AAF800); BoneType defaults to 0 and is read as one byte while bytes remain; the base reader only while bytes
// remain, with end - GetPosition().
// Layout: retail C3DMeshFileChunk base is 0x2c bytes (PDB 0x34): BoneIndex +0x2c, ParentIndex +0x30, BoneName +0x34,
// SamplesPerSecond +0x38, BoneType +0x3c (a 4-byte enum: retail stores a dword), Matrices +0x40 (12-byte vector).
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the CMatrix3x4 vector members are called by their own names.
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
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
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
