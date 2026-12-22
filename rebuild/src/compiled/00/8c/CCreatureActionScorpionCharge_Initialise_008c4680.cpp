// Leaf: ?Initialise@CCreatureAction_ScorpionCharge@@UAEXXZ
// B_SH_UNIT_00657BA0 (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x008C5A50 GetSubDef<CScorpionKingBattleDef> is called by its own name.
#define FABLE_RETAIL_CTCHITONCOLLISION_SETTERS
#define FABLE_RETAIL_CTCPHYSICALSHIELDSPELL_ALLOWREACTIONS
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGE_VIRTUAL_MODEL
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
#include "engine/CTCPhysicalShieldSpell.h"
#include "engine/CTCHitOnCollision.h"
#include "engine/CScorpionKingBattleDef.h"
#include "engine/CCreatureAction_ScorpionCharge.h"

void CCreatureAction_ScorpionCharge::Initialise()
{
    CTCPhysicalShieldSpell* shield;
    if (IS_THING_ALIVE(PTarget) && PTarget->GetTC(TCI_PHYSICAL_SHIELD_SPELL, &shield))
        shield->AllowReactionsOnHitFromAttacker(&*PCreature, true);
    if (!PCreature->HasTC(TCI_HIT_ON_COLLISION)) {
        CTCHitOnCollision* collision = static_cast<CTCHitOnCollision*>(PCreature->AddTC("CTCHitOnCollision", true, 0));
        if (collision) {
            CDefPointer<const CScorpionKingBattleDef> def;
            PCreature->PeekBaseDef().GetSubDef(&def);
            collision->SetPushSidewaysOnHit(true);
            collision->SetDamage(def->ChargeDamage);
        }
    }
    CCombatActionBase::Initialise();
}
