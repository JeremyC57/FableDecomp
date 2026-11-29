// CTCPhysicsLight::OnCreate() -- CTCPhysicsBase::OnCreate, then AffectedByGravity = (the physics def's mass > 0)
// Retail: Fable.exe (TLC, VC7.1) @ 0x007232E0, 62 bytes, CTCPhysicsLight vtable 0x01265DFC slot 4.
// Callees: CTCPhysicsBase::OnCreate @ 0x006B0780, 0x006AFE00 (returns PhysicsDef->+0x38 = PDB CPhysicsDef::Mass; manifest
//   "CTCPhysicsBase::GetAirResistance" -- AirResistance is +0x34 in the PDB). 0x0129BA3C = 0.0f.
// Layout (PDB CTCPhysicsLight, 0x44; no engine header): CTCPhysicsBase 0x40 (engine/CTCPhysicsBase.h), AffectedByGravity bool:1 at +0x40.
// Shape: a bool:1 assigned a float compare: the compare branches and each arm inserts its own constant through the
//   x ^= (x ^ v) & 1 sequence (`mov al,1` / `xor al,al` not folded).
// Leaf: ?OnCreate@CTCPhysicsLight@@UAEXXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
#define FABLE_RETAIL_CTCPHYSICSBASE_GETMASS
#define FABLE_RETAIL_CTCBASE                    // HP14 (F506-2): the polymorphic CTCBase the slot list below derives from
#define FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS    // HP14 (F506-2): CTCPhysicsBase's retail slot list (vftable 0x0125D2C4, 97 slots)
#include "engine/CTCPhysicsBase.h"

extern const float DELTA_NOTIONAL_ZERO; // 0x0129BA3C (0.0f)

struct CTCPhysicsBase_Calls {
    void  OnCreate();                       // CTCPhysicsBase::OnCreate 0x006B0780
};

struct CTCPhysicsLight : CTCPhysicsBase {
    bool AffectedByGravity : 1;             // +0x40 bit 0
    CTCPhysicsBase_Calls* Base() { return reinterpret_cast<CTCPhysicsBase_Calls*>(this); }
    virtual void OnCreate();
};

void CTCPhysicsLight::OnCreate()
{
    Base()->OnCreate();
    AffectedByGravity = GetMass() > DELTA_NOTIONAL_ZERO;     // CTCPhysicsBase::GetMass 0x006AFE00 (?GetMass@CTCPhysicsBase@@QBEMXZ)
}