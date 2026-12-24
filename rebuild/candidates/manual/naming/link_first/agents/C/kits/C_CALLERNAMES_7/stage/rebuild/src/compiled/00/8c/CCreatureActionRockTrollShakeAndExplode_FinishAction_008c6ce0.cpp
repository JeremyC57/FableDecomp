// CCreatureAction_RockTrollShakeAndExplode::FinishAction() -- when the troll's CTrollBattleDef has a death explosion, create it at the troll and make the troll immune to it; finish the combat action and kill the troll
// Leaf: ?FinishAction@CCreatureAction_RockTrollShakeAndExplode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C6CE0, 194 bytes, thiscall, plain `ret` (virtual).
// Identity (proven): RTTI vtable 0x0128154C (.?AVCCreatureAction_RockTrollShakeAndExplode@@) slot 4; Ego_r.pdb
//   ?FinishAction@CCreatureAction_RockTrollShakeAndExplode@@UAEXXZ. Twin: CCreatureAction_RockTrollFallToDeath::FinishAction 0x008C74F0.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CDefClassBase::GetSubDef<CTrollBattleDef> 0x008C78F0, CThing::GetPos 0x004C73D0,
//   CTCDExplosion::Create(long, const C3DVector&) 0x0080C460, CTCDExplosion::SetThingAsImmune 0x0080CBF0, CCombatActionBase::FinishAction
//   0x00859A20, CThing::Kill(bool) 0x004C9B80.
// Shape: GetSubDef's body (shared header) is visible, so VC7.1 keeps the def pointer in ebp after the call; the by-value copy of the base def
//   lives across the whole `&&` condition.
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CTrollBattleDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDExplosion.h"

class CCreatureAction_RockTrollShakeAndExplode : public CCombatActionBase {
public:
    virtual void FinishAction();
};

void CCreatureAction_RockTrollShakeAndExplode::FinishAction()
{
    CDefPointer<const CTrollBattleDef> troll_battle_def;
    if (PCreature->GetPBaseDef()->GetSubDef(&troll_battle_def) && troll_battle_def->DeathExplosionIndex > 0) {
        CThing* explosion = CTCDExplosion::Create(troll_battle_def->DeathExplosionIndex, PCreature->GetPos());
        if (explosion && explosion->HasTC(TCI_EXPLOSION))
            static_cast<CTCDExplosion&>(explosion->GetTCDriver()).SetThingAsImmune(*PCreature);
    }
    CCombatActionBase::FinishAction();
    PCreature->Kill(true);
}
