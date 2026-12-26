// CGameScriptInterface::SetThingAsConscious(const CScriptThing&, bool, const CCharString&) const -- knock a live creature out (fall-stunned, with an animation) or bring it round (recover from stunned)
// Leaf: ?SetThingAsConscious@CGameScriptInterface@@UBEXABVCScriptThing@@_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x008A9610, 162 bytes, `ret 0Ch`; Ego_r.pdb same symbol.
// Body: if thing.IsAlive() (CScriptThing slot 75, +0x12c) and its thing (slot 11, +0x2c) is non-null, not dead
// (+0x91 bit 0), a creature (ThingTypeFlags +0x6c bit 3) holding interface 0x31 (UsingComponents[1] bit 17, +0x24):
// conscious -> SetCurrentAction(CCombatAction_RecoverFromStunned(creature, 0)) (ctor 0x008AE1B0, vtable 0x0127851C, RTTI
// .?AVCCombatAction_RecoverFromStunned@@); else SetCurrentAction(CCombatAction_FallStunned(creature, 0, anim)) (ctor
// 0x008EDA90, Ego_r.pdb ??0CCombatAction_FallStunned@@QAE@AAVCThingCreatureBase@@PAV1@ABVCCharString@@@Z);
// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) 0x006644F0; both temporaries die through
// ~CCombatActionBase 0x0062E900 (the derived destructors are implicit).
// Layout: CThing retail (UsingComponents +0x20, ThingTypeFlags +0x6c, Dead +0x91; PDB +0x7c / +0xa1). The actions are
// Ego_r.pdb 300 / 304 bytes; retail's shared temporary slot is 0x118, so the model gives CCombatActionBase 0x114 bytes and
// RecoverFromStunned its 4 extra bytes. CScriptThing is declared locally with its virtuals (engine/CScriptThing.h
// flattens the vptr).
// Shape: /O2 (16-aligned entry).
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
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_RecoverFromStunned.h"
#include "engine/CCombatAction_FallStunned.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"

void CGameScriptInterface::SetThingAsConscious(const CScriptThing& thing, bool conscious, const CCharString& anim) const
{
    if (thing.IsAlive())
    {
        CThing* t = thing.GetPThing();
        if (t && !t->IsDead() && (t->GetTypeFlags() & 8) && t->HasTC(TCI_ENTITY_MODE_MANAGER))
        {
            CThingCreatureBase* creature = (CThingCreatureBase*)t;
            if (conscious)
                creature->SetCurrentAction(CCombatAction_RecoverFromStunned(*creature, false));
            else
                creature->SetCurrentAction(CCombatAction_FallStunned(*creature, 0, anim));
        }
    }
}