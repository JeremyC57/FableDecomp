// CTCPhysicsLight::OnCreate() -- CTCPhysicsBase::OnCreate, then AffectedByGravity = (the physics def's mass > 0)
// Retail: Fable.exe (TLC, VC7.1) @ 0x007232E0, 62 bytes, CTCPhysicsLight vtable 0x01265DFC slot 4.
// Callees: CTCPhysicsBase::OnCreate @ 0x006B0780, 0x006AFE00 (returns PhysicsDef->+0x38 = PDB CPhysicsDef::Mass; manifest
//   "CTCPhysicsBase::GetAirResistance" -- AirResistance is +0x34 in the PDB). 0x0129BA3C = 0.0f.
// Layout (PDB CTCPhysicsLight, 0x44; no engine header): CTCPhysicsBase 0x40 (engine/CTCPhysicsBase.h), AffectedByGravity bool:1 at +0x40.
// Shape: a bool:1 assigned a float compare: the compare branches and each arm inserts its own constant through the
//   x ^= (x ^ v) & 1 sequence (`mov al,1` / `xor al,al` not folded).
// Leaf: ?OnCreate@CTCPhysicsLight@@UAEXXZ
// HP15 (2026-11-29, HP14 follow-up): the CTCPhysicsBase_Calls stand-in is gone; with FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS the base
//   declares OnCreate, so the qualified call binds the PDB self of 0x006B0780 (Ego_r.pdb / FableWin.pdb ?OnCreate@CTCPhysicsBase@@UAEXXZ).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
#define FABLE_RETAIL_CTCPHYSICSBASE_GETMASS
#define FABLE_RETAIL_CTCBASE                    // HP14 (F506-2): the polymorphic CTCBase the slot list below derives from
#define FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS    // HP14 (F506-2): CTCPhysicsBase's retail slot list (vftable 0x0125D2C4, 97 slots)
#include "engine/CTCPhysicsBase.h"

extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (0.0f)

struct CTCPhysicsLight : CTCPhysicsBase {
    bool AffectedByGravity : 1;             // +0x40 bit 0
    virtual void OnCreate();
};

void CTCPhysicsLight::OnCreate()
{
    CTCPhysicsBase::OnCreate();                                // 0x006B0780 ?OnCreate@CTCPhysicsBase@@UAEXXZ (slot 4 of the opt-in list; qualified: a direct call)
    AffectedByGravity = GetMass() > DELTA_NOTIONAL_ZERO;     // CTCPhysicsBase::GetMass 0x006AFE00 (?GetMass@CTCPhysicsBase@@QBEMXZ)
}