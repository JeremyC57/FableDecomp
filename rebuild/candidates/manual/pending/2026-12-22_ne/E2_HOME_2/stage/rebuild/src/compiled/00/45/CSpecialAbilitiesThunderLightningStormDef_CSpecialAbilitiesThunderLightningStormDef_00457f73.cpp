// CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef() -- the CParentDefClassBase base, this def's vtable, and its CDefString members unset (TablePos -1)
// Leaf: ??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457F73, 26 bytes, thiscall, plain `ret`, returns this.
// Identity (proven): stores vtable 0x01234814 (RTTI .?AVCSpecialAbilitiesThunderLightningStormDef@@ : CParentDefClassBase : CDefClassBase : ...); FableWin.pdb / Ego_r.pdb
//   ??0CSpecialAbilitiesThunderLightningStormDef@@QAE@XZ; the -1 stores sit on the class's CDefString members (Ego_r.pdb layout, retail = Ego_r.pdb - 4).
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370.
// Shape (family K089, representative 0x0044C1DC): the implicit-style default constructor in a size TU: the base call, the
//   vtable store, each CDefString's inline `TablePos(-1)` as `or dword ptr [m],-1`; the POD members stay uninitialised.
// CDefString is defined above the size pragma: VC7.1 compiles an inline function's out-of-line COMDAT under the optimize setting in force
//   where it is defined, so the default constructor's copy is retail's 9-byte ??0CDefString (0x0042D9D0), not a size-form variant.
class CDefString {                                       // 4 bytes, an index into the def string table
public:
    long TablePos;
    CDefString() : TablePos(-1) { }
};
#pragma optimize("s", on)
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"
class CSpecialAbilitiesThunderLightningStormDef : public CParentDefClassBase {
public:
    CSpecialAbilitiesThunderLightningStormDef();
    long       NumBeams;                                // +0x3C
    float      StartRadius;                             // +0x40
    float      EndRadius;                               // +0x44
    float      SkyBeamStartTime;                        // +0x48
    float      MainBeamsStartTime;                      // +0x4C
    float      BeamRotationStartSpeed;                  // +0x50
    float      BeamRotationEndSpeed;                    // +0x54
    float      TotalLifetime;                           // +0x58
    float      Damage;                                  // +0x5C
    CDefString InitSound;                               // +0x60
    CDefString LoopingSound;                            // +0x64
};
inline CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceConstructor(CSpecialAbilitiesThunderLightningStormDef* object) { object->CSpecialAbilitiesThunderLightningStormDef::CSpecialAbilitiesThunderLightningStormDef(); }
#pragma inline_depth()
}
