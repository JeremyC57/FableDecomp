// NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::ReadBinary(CDataInputStream& in) -- read the two flags and the offset count, size and fill the offset limit/speed arrays, then either snapshot the current spline as the previous one or clear the previous spline's points
// Leaf: ?ReadBinary@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B22100, 528 bytes, `ret 4`.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (slow path of each inlined Read),
//   CArray<C3DVector>::resize(n, const C3DVector&) 0x0075C040, CDataInputStream::Read3DVector 0x009950F0 (C3DVector by
//   hidden pointer), CArray<C3DVector>::operator= 0x0075B8D0 (inside CCardinalSpline's implicit operator=).
// Shape: inlined ReadEBOOL/ReadULONG (the CSplinePosParamData::ReadBinary 0x00B21C90 family), both resizes share one
//   uninitialised C3DVector() slot, the loop stores through `*(begin() + i)` (the array start is loaded before the
//   Read3DVector call), and the else arm is the inline STLport clear() = erase(begin(), end()) whose copy loop runs
//   over the empty [finish, finish) range.
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCARDINALSPLINE_APPENDCONTROLPOINT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#include "engine/C3DVector.h"
#include "engine/CDataInputStream.h"
#include "engine/CPSCSplineBase.h"

namespace NParticleEngine {
void CPSCSplineBase::CSplineRandomOffsetData::ReadBinary(CDataInputStream& in)
{
    OffsetOnlyAtStartup = in.ReadEBOOL();
    ResetEachFrame = in.ReadEBOOL();
    unsigned long count = in.ReadULONG();
    SplinePosOffsetLimits.resize(count);
    SplinePosOffsetSpeed.resize(count);
    for (unsigned long i = 0; i < count; ++i) {
        SplinePosOffsetLimits[i] = in.Read3DVector();
        SplinePosOffsetSpeed[i] = in.Read3DVector();
    }
    if (OffsetOnlyAtStartup)
        PreviousSpline = ThisSpline;
    else
        PreviousSpline.DeleteAllControlPoints();
}
}