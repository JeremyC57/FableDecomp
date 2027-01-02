// NBBBMaths::CLinearSpline::~CLinearSpline() -- free the processed points, then the control points
// Leaf: ??1CLinearSpline@NBBBMaths@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F3DE0, 36 bytes, thiscall; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, tc_lightning_orb.obj; written by the compiler there and here. CDualArrayRecord, the name before, was made up.
// Callee: free 0x00BFEA14, twice.
#include "engine/NBBBMaths_CLinearSpline.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the destructor; internal to this unit, never called.
void DestroySpline(NBBBMaths::CLinearSpline* spline) { spline->~CLinearSpline(); }
void (*const DestroySplineUse)(NBBBMaths::CLinearSpline*) = &DestroySpline;
}
