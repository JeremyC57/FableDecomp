// NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::Update() -- unless offsets are applied only at start-up: keeps the current spline as the previous one, optionally resets the current spline to the initial one, then re-offsets the spline positions
// Leaf: ?Update@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21160, 79 bytes (+1 int3 padding). Callees: retail
// CArray<C3DVector>::operator= @ 0x0075B8D0 (manifest "Std_Vector_Assign"; self-test, /12 sizes), and
// CSplineRandomOffsetData::OffsetSplinePositions @ 0x00B206B0 (tail jump). Caller: 0x00B215EE.
// Layout (PDB CSplineRandomOffsetData, retail-sized: CArray is three pointers here, so CCardinalSpline is 0x14 bytes):
// InitialSpline +0x0, ThisSpline +0x4, PreviousSpline +0x18, OffsetOnlyAtStartup +0x2C, ResetEachFrame +0x2D (the two
// CArray<C3DVector> limit/speed arrays follow and are not touched here).
// Shape: CCardinalSpline's assignment is the memberwise copy (out-of-line CArray assignment, then Tension and
// EndPointsConnected through registers) inlined at both sites; the bool flags are `mov al ; test al,al` tests; the
// final member call is a sibling-call `jmp`.
// Naming (NF126, 2026-11-20, q4802): the local CArray<T> (hand-declared operator=, bound 0x0075B8D0 as ??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z)
//   and CCardinalSpline models replaced by the shared engine/CCardinalSpline.h (the 0x00B211B0 recipe defines): the spline copies are the
//   implicit CCardinalSpline::operator=, whose ControlPoints copy calls std::vector<C3DVector>::operator= 0x0075B8D0 (Ego_r.pdb + FableWin.pdb).
#define FABLE_RETAIL_CPSCSPLINEBASE_INITIALISE_PARTS
#define FABLE_RETAIL_CPSCSPLINEBASE_UPDATE_PASS26
#define FABLE_RETAIL_NPARTICLEENGINE_CPSCSPLINEBASE_CSPLINERANDOMOFFSETDATA_UPDATE_ONE
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCARDINALSPLINE_GETSPLINEPOSITION
#include "engine/CCardinalSpline.h"
#include "engine/CPSCSplineBase.h"
void NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::Update()
{
    if (OffsetOnlyAtStartup)
        return;
    PreviousSpline = ThisSpline;
    if (ResetEachFrame)
        ThisSpline = InitialSpline;
    OffsetSplinePositions();
}
