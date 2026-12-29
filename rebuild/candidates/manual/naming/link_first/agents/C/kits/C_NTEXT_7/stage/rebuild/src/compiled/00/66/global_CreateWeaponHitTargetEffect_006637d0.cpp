// CreateWeaponHitTargetEffect(const CThing*, const C3DVector&, const C3DVector&, bool, bool, bool) -- shows the lateral-slash effect of a weapon at the point of a hit, turned to the direction of the blow
// Leaf: ?CreateWeaponHitTargetEffect@?A0x9aa601b7@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z
// (The function stands in an unnamed namespace, whose hash in the Leaf varies with the file path.)
// Flags: /d2inlS20
// Inline-budget: /d2inlS20 -- Fable.exe has CThing::GetTCDriver and CRightHandedSet::Set expanded here (444 bytes, equal with the flag);
//   without it VC7.1 calls both and the function has 430 bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x006637D0, 444 bytes, `ret 10h`; Ego_r.pdb and FableWin.pdb have it in the same unnamed namespace.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30, CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880 / SetEmitterPosition
//   0x006E0500 / SetEmitterOrientation 0x006E0480, CTCPhysicsBase::GetRHSet() const (slot 72, +0x120), C3DVector::AccurateNormalise 0x00A14440.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

namespace {
void __fastcall CreateWeaponHitTargetEffect(const CThing* weapon, const C3DVector& position, const C3DVector& direction,
                                            bool flourish, bool knockdown, bool counter);
}
// Keeps the internal function emitted (VC7.1 discards an unreferenced one).
void __fastcall CreateWeaponHitTargetEffect_Use(const CThing* weapon, const C3DVector& position, const C3DVector& direction,
                                                bool flourish, bool knockdown, bool counter)
{
    CreateWeaponHitTargetEffect(weapon, position, direction, flourish, knockdown, counter);
}

namespace {
void __fastcall CreateWeaponHitTargetEffect(const CThing* weapon, const C3DVector& position, const C3DVector& direction,
                                            bool flourish, bool knockdown, bool counter)
{
    if (!weapon || weapon->IsDead())
        return;
    CDefPointer<const CSpecialEffectsDef> def;
    long effect = -1;
    CCharString name(flourish ? "LATERAL_SLASH_FLOURISH" : knockdown ? "LATERAL_SLASH_KNOCKOUT"
                     : counter ? "LATERAL_SLASH_COUNTER_BLOCK" : "LATERAL_SLASH_NORMAL");
    if (weapon->PeekBaseDef().GetSubDef(&def) && def->GetEffectFromString(name, effect)) {
        CThing* thing = CTCDParticleEmitter::Create(effect, weapon->GetPos(), false);
        if (thing) {
            CTCDParticleEmitter* emitter = 0;
            thing->GetTCDriver(&emitter);
            emitter->SetEmitterPosition(position);
            C3DVector up = weapon->GetPhysicsTC()->GetRHSet().GetUp();
            up.AccurateNormalise();
            C3DVector forward = direction;
            forward -= up * forward.Dot(up);
            forward.AccurateNormalise();
            CRightHandedSet orientation;
            orientation.Set(up, forward);
            emitter->SetEmitterOrientation(orientation);
        }
    }
}
}
