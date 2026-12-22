// Leaf: ?FinishAction@CCreatureAction_RockTrollShakeAndExplode@@UAEXXZ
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
