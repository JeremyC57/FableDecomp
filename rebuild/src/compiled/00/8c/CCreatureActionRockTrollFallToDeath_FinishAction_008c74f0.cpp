// CCreatureAction_RockTrollFallToDeath::FinishAction() -- create the fall explosion, make the troll immune to it, finish the combat action, then begin the shake-and-explode action
// Leaf: ?FinishAction@CCreatureAction_RockTrollFallToDeath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C74F0, 260 bytes, virtual.
// Callees: CDefClassBase::GetSubDef<CTrollBattleDef> 0x008C78F0, CTCDExplosion::Create 0x0080C460, CTCDExplosion::SetThingAsImmune 0x0080CBF0,
//   CCombatActionBase::FinishAction 0x00859A20, CThingCreatureBase::SetCurrentAction.
// TU: this unit stores the class table 0x0128154C of CCreatureAction_RockTrollShakeAndExplode.
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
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
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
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
#include "engine/CSoundPair.h"

class CCreatureAction_RockTrollShakeAndExplode : public CCombatActionBase {
public:
    CCreatureAction_RockTrollShakeAndExplode(CThingCreatureBase& creature);
    virtual void FinishAction();
    virtual void Initialise();
    virtual CCreatureActionBase* Clone() const;
};
class CCreatureAction_RockTrollFallToDeath : public CCombatActionBase {
public:
    virtual void FinishAction();
};

void CCreatureAction_RockTrollFallToDeath::FinishAction()
{
    CDefPointer<const CTrollBattleDef> troll_battle_def;
    if (PCreature->GetPBaseDef()->GetSubDef(&troll_battle_def) && troll_battle_def->FallDownExplosionIndex > 0) {
        CThing* explosion = CTCDExplosion::Create(troll_battle_def->FallDownExplosionIndex, PCreature->GetPos());
        if (explosion && explosion->HasTC(TCI_EXPLOSION))
            static_cast<CTCDExplosion&>(explosion->GetTCDriver()).SetThingAsImmune(*PCreature);
    }
    CCombatActionBase::FinishAction();
    PCreature->SetCurrentAction(CCreatureAction_RockTrollShakeAndExplode(*PCreature));
}

CCreatureAction_RockTrollShakeAndExplode::CCreatureAction_RockTrollShakeAndExplode(CThingCreatureBase& creature)      // 0x008C7BB0
    : CCombatActionBase(creature, 250, CSoundPair())
{
}
