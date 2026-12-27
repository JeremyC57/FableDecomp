// NParticleEngine::CPSCSplineBase::CPSCSplineBase() -- particle spline component base: CPSCBase part, a cardinal spline seeded with two zero control points (tension 0.5, ends not connected), and empty random-offset / position-parameter data pointers
// Leaf: ??0CPSCSplineBase@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21530, length 112 bytes.
// Callees: NParticleEngine::CPSCBase::CPSCBase @ 0x00AF2620, CCardinalSpline::CCardinalSpline(const C3DVector&, const C3DVector&,
//          float, bool) @ 0x00A56AA0 (manifest "CPSCSplineBase_Initialize"; it zeroes the control-point vector, stores tension and
//          the flag and pushes both points). Vtable 0x012A0B14 (NParticleEngine::CPSCSplineBase).
// Layout: retail CPSCBase is 0xc bytes; SplineAnimSpeed +0xc (left unset), Spline +0x10 (CCardinalSpline, retail 0x14: a
// 12-byte vector, Tension, EndPointsConnected), SplineRandomOffsetData +0x24, SplinePosParamData +0x2c (counted pointers).
// Shape: the spline is a mem-initialiser with two C3DVector(0,0,0) temporaries (built in the frame after the vtable
// store, between the argument pushes); the counted pointers' inline constructors zero their words afterwards.
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CCARDINALSPLINE_TWOPOINT_CTOR
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#include "engine/CPSCSplineBase.h"

namespace NParticleEngine {
CPSCSplineBase::CPSCSplineBase()
    : Spline(C3DVector(0.0f, 0.0f, 0.0f), C3DVector(0.0f, 0.0f, 0.0f), 0.5f, false)
{
}
}
