// CRecordOwner_00aaf800::AddRecord(const SRecord_00aaf800& value) -- push a 48-byte record onto the owner's retail vector at +0x40: when there is room copy it into place (null-checked placement new, `rep movsd` of 12 dwords) and advance `last`, else the reallocating insert with the scalar tag temporary homed in the dead argument slot
// Leaf: ?AddMatrix@C3DAnimFileSequenceChunk@@QAEXABVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAF800, length 63 bytes (+ int3 padding).
// Callees: CRetailVector_00aaf800::InsertGrow(last, value, const SScalarTag&, 1, true) @ 0x00AAFE50 (the manifest label "Vector_InsertAt").
// The chunk label "CInputManager::EventScanStart" is propagated; named by its effect. Shape: `lea eax,[ecx+40h]` is the vector
// (the push_back is inlined into a one-argument member of the owner), `add dword ptr [eax+4],30h`, `ret 4`; the same shape
// as the landed 28-/44-byte push_backs (0x00412970 / 0x006E5390).
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the row is C3DAnimFileSequenceChunk::AddMatrix.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READMATRIX3X4
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_ADDMATRIX
#define FABLE_RETAIL_C3DANIMFILESEQUENCECHUNK_CLEARMATRICES
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "engine/CMatrix3x4.h"
#include "engine/CDataInputStream.h"
#include "engine/C3DAnimFileSequenceChunk.h"
void C3DAnimFileSequenceChunk::AddMatrix(const CMatrix3x4& matrix)
{
    Matrices.push_back(matrix);
}
