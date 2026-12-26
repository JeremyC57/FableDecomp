// CTCResurrectionItem::OnItemUsed(CThingCreatureBase& creature) -- the resurrection item revives the creature: full health, the current action finished and replaced by the knockdown recover-from-death action, the def's particle effect attached at its position, then the item thing is destroyed
// Leaf: ?OnItemUsed@CTCResurrectionItem@@QAEXAAVCThingCreatureBase@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F04C0, 203 bytes (`ret 4`; PDB ?OnItemUsed@CTCResurrectionItem@@QAEXAAVCThingCreatureBase@@@Z).
// Callees: CThingCreatureBase::FinishCurrentAction() @ 0x00662650, CCombatAction_GenericStrikeResponseKnockdownRecoverBase(
//   CThingCreatureBase*, bool) @ 0x00867AF0 (then the RecoverFromDeath vtable 0x01271A64, rtti-vtables.tsv), SetCurrentAction(const
//   CCombatActionBase&) @ 0x006644F0, ~CCombatActionBase @ 0x0062E900, CThing::GetPos() const @ 0x004C73D0, CreateEffectThing(
//   long, const C3DVector*, bool) @ 0x006E0880 (`__fastcall`), CCharString(const char*, long) @ 0x0099EBF0 / ~ @ 0x0099EAE0,
//   CTCDParticleEmitter::AttachToThing(CThing*, long, const CCharString&, long, float) @ 0x006E0BE0, CThing::Kill(bool) @ 0x004C9B80.
// Layout: Ego_r.pdb CTCResurrectionItem PDef +0x0c, CResurrectionItemDef OnUseParticleEffect +0x28; CThingPhysical MaxHealth +0xb0
//   / Health +0xb4 (PDB +0xc8/+0xcc); the effect thing's interface-0x4b component cached at +0x5c (CThing::PTCDriver, PDB +0x6c).
// Shape: the action is a temporary of a derived class with an inline ctor over the out-of-line base ctor and an implicit
//   destructor (only the base destructor call remains); the def is read into a named local (kept in edi for both tests); the
//   emitter is `T* p = 0; if (HasTC(k)) p = member;`; the "" helper name is an implicit conversion built before the pushes.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETHEALTH
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVERFROMDEATH_CLASS
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTCBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CResurrectionItemDef.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath.h"
class CTCResurrectionItem { public:
    virtual void v00();
    CThing*       ParentThing;                         // +0x04 (CTCBase)
    bool          ToBeRemoved;                         // +0x08
    bool          IsInGlobalUpdateTCs;                 // +0x09
    unsigned char _pad0a[2];
    const CResurrectionItemDef* PDef;                  // +0x0c CDefPointer
    void OnItemUsed(CThingCreatureBase& creature);
};

void CTCResurrectionItem::OnItemUsed(CThingCreatureBase& creature)
{
    creature.SetHealth(creature.GetMaxHealth());
    creature.FinishCurrentAction();
    creature.SetCurrentAction(CCombatAction_GenericStrikeResponseKnockdownRecoverFromDeath(creature, false));
    const CResurrectionItemDef* def = PDef;
    if (def && def->OnUseParticleEffect > 0) {
        CThing* effect = CTCDParticleEmitter::Create(def->OnUseParticleEffect, creature.GetPos(), false);
        if (effect && !effect->IsDead()) {
            CTCDParticleEmitter* emitter = 0;
            effect->PeekTCDriver(&emitter);
            emitter->AttachToThing(creature, 8, "", 0, 0.0f);
        }
    }
    ParentThing->Kill(true);
}
