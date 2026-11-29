// CTCCreatureFlyOnSpline::FrameUpdate() -- advance along the flight spline: step the progress (wrapping to its fractional part when looping, then clamping to [0, 1]), move the creature to the new spline position and, when it moved noticeably, orient it along the normalised travel direction (up = (dir.Y, -dir.X, 0) x dir)
// Leaf: FrameUpdate
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pCount->Info are the header CCountedPointer's (same offsets).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Grade: RELOCATION_MATCH -- the CrossProduct is the landed 0x007A1870 shape ((float)(double) per component through component pointers), which puts retail's Up.X fstp before the Forward.Y copy
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007DCCB0, 400 bytes (`ret`).
// Callees: __ftol2 @ 0x00BFEA70, CCardinalSpline::GetSplinePosition(C3DVector&, float) const @ 0x00A567A0 (twice), the physics
// component's virtual slots 30 SetPosition (+0x78) and 75 SetRHSet (+0x12c, {up, forward}), C3DVector::AccurateNormalise() @ 0x00A14440.
// Globals: 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8, the epsilon 1e-4f @ 0x0129BA3C (variable, squared).
// Layout: as the landed SetSpline 0x007DCFD0 (PSpline +0x0c, Progress +0x20, DeltaProgress +0x24, Looping +0x28; the thing's
// physics component at +0x60).
// Shape: the spline pointer's object is tested and cached for the first position call; the previous progress is a named local
// that the looping path overwrites with the wrapped progress (sharing the __ftol2 integer's slot); the physics component is a
// local taken before the orientation is built (the CTCCreatureFlyInCircles::FrameUpdate 0x007DE030 orientation code).
extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (1e-4f)
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
    C3DVector(const C3DVector& v) : X(v.X), Y(v.Y), Z(v.Z) { }
    C3DVector operator-(const C3DVector& v) const { return C3DVector(X - v.X, Y - v.Y, Z - v.Z); }
    float GetLengthSquared() const { return X * X + Y * Y + Z * Z; }
    C3DVector& AccurateNormalise();                     // 0x00A14440 ?AccurateNormalise@C3DVector@@QAEAAV1@XZ
};
inline C3DVector CrossProduct(const C3DVector& a, const C3DVector& b)
{
    const float* pa = &a.X; const float* pb = &b.X;
    return C3DVector((float)(double)(pb[2] * pa[1] - pa[2] * pb[1]), (float)(double)(*(&b.Y - 1) * pa[2] - pa[0] * pb[2]), (float)(double)(pb[1] * pa[0] - pa[1] * *(&b.Y - 1)));
}
class CRightHandedSet { public:
    C3DVector Up;
    C3DVector Forward;
    CRightHandedSet(const C3DVector& up, const C3DVector& forward) : Up(up), Forward(forward) { }
    CRightHandedSet(const CRightHandedSet& o) : Up(o.Up), Forward(o.Forward) { }
};
class CTCPhysicsBase { public:
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2)
    virtual void SetPosition(const C3DVector& pos);     // slot 30 (+0x78)
    VF(31) VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39)
    VF10(4) VF10(5) VF10(6)
    VF(70) VF(71) VF(72) VF(73) VF(74)
    virtual void SetRHSet(const CRightHandedSet& set);  // slot 75 (+0x12c)
#undef VF10
#undef VF
};
#include "engine/CThing.h"
// NF34 name fix: Ego_r.pdb + FableWin.pdb ?GetSplinePosition@CCardinalSpline@@QBEXAAVC3DVector@@M@Z (const, reference).
class CCardinalSpline { public:     // pre-existing local model (the row's own C3DVector clashes with engine/CCardinalSpline.h)
    void GetSplinePosition(C3DVector& position, float progress) const;    // 0x00A567A0
};
struct SCountBlock;
#include "engine/CCountedPointer.h"
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCCreatureFlyOnSpline stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCCreatureFlyOnSpline : public CTCBase  { public:
    CCountedPointer<CCardinalSpline> PSpline;           // +0x0c
    void* EngineHandles[3];                             // +0x14 vector<CEnginePrimitiveHandle>
    float Progress;                                     // +0x20
    float DeltaProgress;                                // +0x24
    bool  Looping;                                      // +0x28
    void FrameUpdate();
};

void CTCCreatureFlyOnSpline::FrameUpdate()
{
    if (!PSpline.Data)
        return;
    float lastProgress = Progress;
    Progress += DeltaProgress;
    if (Looping) {
        Progress -= (long)Progress;
        lastProgress = Progress;
    }
    if (Progress < 0.0f)
        Progress = 0.0f;
    else if (Progress > 1.0f)
        Progress = 1.0f;
    C3DVector lastPos;
    PSpline->GetSplinePosition(lastPos, lastProgress);
    C3DVector pos;
    PSpline->GetSplinePosition(pos, Progress);
    ParentThing->GetPhysicsTC()->SetPosition(pos);
    C3DVector dir = pos - lastPos;
    if (dir.GetLengthSquared() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        dir.AccurateNormalise();
        CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
        CRightHandedSet set(CrossProduct(C3DVector(dir.Y, -dir.X, 0.0f), dir), dir);
        physics->SetRHSet(set);
    }
}