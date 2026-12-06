// CCombatAction_ControlledStrafeJump::CCombatAction_ControlledStrafeJump(CThingCreatureBase*, CThing*, const C3DVector&, const C3DVector&) -- a strafe-jump combat action (code 150, no sounds) that keeps flattened copies of the required and the original facing: each is normalised, or replaced by the owner's current facing when it is (nearly) zero
// Leaf: ??0CCombatAction_ControlledStrafeJump@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085C190, 337 bytes (352 with padding). `ret 10h`; vtable 0x01276974.
// Identity: ??0CCombatAction_ControlledStrafeJump@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVC3DVector@@2@Z (Ego_r.pdb + FableWin.pdb; reference
//   forms, public user-declared ctor); stores the RTTI vftable ??_7CCombatAction_ControlledStrafeJump@@6B@ 0x01276974.
// Callees: CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30, C3DVector::AccurateNormalise 0x00A14440, the
//   owner's PhysicsTC (+0x60) CTCPhysicsBase::GetFacingVector() (slot 70, +0x118, C3DVector by hidden pointer). Float pool 0x0129BA3C
//   ?DELTA_NOTIONAL_ZERO@@3MB (1e-4f, read as a variable).
// Shape: the body assigns AddedRollMode, then the two facings (implicit copies through `lea` + eax); both Z components are cleared in the body
//   (OriginalFacing first); each facing is `if (v.GetSquaredMagnitude() > eps * eps) v.AccurateNormalise(); else v = owner.GetPhysicsTC()->GetFacingVector();`.
// Model (DEF11 port, 2026-12-06; DEF7 ruling 2): the shared engine/CCombatAction_ControlledStrafeJump.h (VIRTUAL_MODEL) with the add-only opt-in
//   _C3DVECTOR_MEMBERS (C3DVector RequiredFacing / OriginalFacing at +0x114 / +0x120, the PDB ctor), CCombatActionBase.h's TARGETCTOR ctor, and the
//   owner's CThing::PhysicsTC through engine/CThingCreatureBase.h / CTCPhysicsBase.h. Was a row-local model (pointer-form self, short Leaf line).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTION_CONTROLLEDSTRAFEJUMP_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_CONTROLLEDSTRAFEJUMP_C3DVECTOR_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCombatAction_ControlledStrafeJump.h"

extern const float DELTA_NOTIONAL_ZERO;                 // 0x0129BA3C (1e-4f)

CCombatAction_ControlledStrafeJump::CCombatAction_ControlledStrafeJump(CThingCreatureBase& owner, CThing& target,
                                                                       const C3DVector& requiredFacing, const C3DVector& originalFacing)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
    AddedRollMode = false;
    RequiredFacing = requiredFacing;
    OriginalFacing = originalFacing;
    OriginalFacing.Z = 0.0f;
    RequiredFacing.Z = 0.0f;
    if (RequiredFacing.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
        RequiredFacing.AccurateNormalise();
    else
        RequiredFacing = owner.GetPhysicsTC()->GetFacingVector();
    if (OriginalFacing.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
        OriginalFacing.AccurateNormalise();
    else
        OriginalFacing = owner.GetPhysicsTC()->GetFacingVector();
}
