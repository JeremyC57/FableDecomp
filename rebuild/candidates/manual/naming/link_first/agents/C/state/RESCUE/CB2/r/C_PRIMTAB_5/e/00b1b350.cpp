// NParticleEngine::CPSCSpline::CPSCSpline() -- CPSCSplineBase constructor, then five members cleared in the body (+0x3c, +0x34, +0x39, +0x38, +0x3a) before the vtable store
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1B350, length 48 bytes.
// Callees: NParticleEngine::CPSCSplineBase::CPSCSplineBase @ 0x00B21530. Vtable 0x012A0934 (NParticleEngine::CPSCSpline, rtti-vtables.tsv).
// Manifest label "CGameJoystickManager::CGameJoystickManager" is propagated; the vtable names the class.
// Shape: the stores are not in offset order (+0x3c before +0x34), so they are body assignments in source order rather than an
// initialiser list (which VC emits in declaration order); all of them precede the vtable store.
// Leaf: ??0CPSCSpline@NParticleEngine@@QAE@XZ
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#define FABLE_RETAIL_CPSCSPLINEBASE_MEMBERS
#include "engine/CPSCSpline.h"

namespace NParticleEngine {
CPSCSpline::CPSCSpline()
{
    SplineAnimSpeed = 0;
    SplineCurrentPosition = 0;
    SplineBounce = false;
    ReverseSpline = false;
    ScaleSplineSpeed = false;
}
}
