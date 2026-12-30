// CThingFilter_IsInTargetingRangeAndFOV::operator()(CThing* thing) const -- a thing passes when it is (almost) at the targeting position, or within the targeting range for it and either inside the targeting cone or the targeter's live lock target
// Leaf: ??RCThingFilter_IsInTargetingRangeAndFOV@?A0x3e4fd506@@QBE_NABVCThing@@@Z
// Naming (R1, 2026-12-24): the self was ??RCThingFilter_IsInTargetingRangeAndFOV@@QBE_NPAVCThing@@@Z.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation); local free operator- removed (the header member operator- is the same inline member-wise computation).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Grade: RELOCATION_MATCH -- the lock-target test is IS_THING_ALIVE as `template<class T> bool IS_THING_ALIVE(T* const&)` (retail's own IS_THING_ALIVE<T*> signature, 0x0040DCE0), which tests the member in eax; the radius argument goes through an inline Targeter->GetPhysicsTC() accessor so all IsInFOV ctor arguments load before the pushes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008090E0, length 190 bytes, `ret 4`, bool in al.
// Callees: CThing::GetPos @ 0x004C73D0, GetTargetingRangeForTarget(CThing*, CThing*, CThing*) @ 0x00802B60
//   (`__fastcall`, float), CThingFilter_IsInFOV::CThingFilter_IsInFOV(const C3DVector&, const C3DVector&, float, float, bool)
//   @ 0x006A7150 and CThingFilter_IsInFOV::operator()(const CThing&) const @ 0x006A7390 (engine_api.tsv said (CThing*); NF55: Ego_r).
// Global: DELTA_NOTIONAL_ZERO (1e-4f).
// Layout: CThingFilter_IsInTargetingRangeAndFOV (48 bytes, see the constructor 0x00809030): Position +0, FacingVector
//   +0xc, Targeter +0x18, PTargetLockThing +0x1c, PCarriedThing +0x24, TargetingFOV +0x28, AngleTest3D +0x2c; retail
//   CThing PhysicsTC +0x60, Dead +0x91 bit 0; CTCPhysicsBase Radius +0x34; CThingFilter_IsInFOV is 36 bytes (the frame).
// Shape: the delta is `thing.GetPos() - Position` through an inline operator-, its squared length the inline chain
//   `s = Z*Z; s += Y*Y; s += X*X;` kept in a named float local (parked in the dead argument slot); the cone test is a temporary
//   CThingFilter_IsInFOV called in place; the lock-target test is the inline IS_THING_ALIVE plus an identity compare.
#include "engine/C3DVector.h"

class CTCPhysicsBase { public:
    unsigned char _pad00[0x34];
    float Radius;                               // +0x34
};
#include "engine/CThing.h"
template<class T> inline bool IS_THING_ALIVE(T* const& thing) { return thing && !thing->IsDead(); }

extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)
namespace { float __fastcall GetTargetingRangeForTarget(const CThing& target, const CThing& targeter, const CThing* carried); }   // 0x00802B60 (file-static)

// agentNF55 (round 7): the local CThingFilter_IsInFOV model is gone; the shared engine/CThingFilter_IsInFOV.h (ctor opt-in
// FABLE_RETAIL_CTHINGFILTER_ISINFOV_CTOR, 0x006A7150) and its const CThing& overload: 0x006A7390 is Ego_r.pdb
// ??RCThingFilter_IsInFOV@@QBE_NABVCThing@@@Z, the overload a `const CThing&` argument selects (this operator is Ego_r / FableWin
// ??RCThingFilter_IsInTargetingRangeAndFOV@?A0x58ed6966@@QBE_NABVCThing@@@Z, so the original passes the thing by reference).
#define FABLE_RETAIL_CTHINGFILTER_ISINFOV_CTOR
#include "engine/CThingFilter_IsInFOV.h"

class CTargetingDef;
namespace {
class CThingFilter_IsInTargetingRangeAndFOV { public:
    C3DVector Position;                         // +0x00
    C3DVector FacingVector;                     // +0x0c
    CThing* Targeter;                           // +0x18
    CThing* PTargetLockThing;                   // +0x1c
    CTargetingDef* TargetingDef;                // +0x20
    CThing* PCarriedThing;                      // +0x24
    float TargetingFOV;                         // +0x28
    bool AngleTest3D;                           // +0x2c
    bool operator()(const CThing& thing) const;
};

bool CThingFilter_IsInTargetingRangeAndFOV::operator()(const CThing& thing) const
{
    float distanceSquared = (thing.GetPos() - Position).GetSquaredMagnitude();
    if (distanceSquared < DELTA_NOTIONAL_ZERO)
        return true;
    float range = GetTargetingRangeForTarget(thing, *Targeter, PCarriedThing);
    if (distanceSquared < range * range) {
        if (CThingFilter_IsInFOV(Position, FacingVector, TargetingFOV, Targeter->GetPhysicsTC()->Radius, AngleTest3D)(thing)
            || (IS_THING_ALIVE(PTargetLockThing) && PTargetLockThing == &thing))
            return true;
    }
    return false;
}
// Naming (CX1 link-first, 2026-12-19): callee 0x00802B60 is the file-static `GetTargetingRangeForTarget(const CThing&, const CThing&, const CThing*)` of this translation unit (Ego_r.pdb + FableWin.pdb ?GetTargetingRangeForTarget@?A0x58ed6966@@YIMABVCThing@@0PBV2@@Z); the call now binds it in an anonymous namespace with the PDB signature (was a global-namespace declaration taking three pointers; same bytes).
}
