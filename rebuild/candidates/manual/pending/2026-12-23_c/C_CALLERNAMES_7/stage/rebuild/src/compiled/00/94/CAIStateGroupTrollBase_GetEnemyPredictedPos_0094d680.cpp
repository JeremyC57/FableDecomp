// CAIStateGroup_TrollBase::GetEnemyPredictedPos() -- predict where the enemy will be when a thrown rock lands: its position plus ten times the physics displacement scaled by the troll def's AttackPosPredictiveness (0 without the sub-def)
// Leaf: ?GetEnemyPredictedPos@CAIStateGroup_TrollBase@@IAE?AVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094D680, length 249 bytes (+ int3 padding), C3DVector by hidden pointer (`ret 4`).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PEnemy, three times), CThing::GetPos 0x004C73D0 (twice),
//   CDefClassBase::GetSubDef<CTrollBattleDef> 0x008C78F0 on the creature's def, the def's virtual slot 1. Constant 10.0f 0x01237F0C.
// Shape: the scale is declared before the def pointer, so its zero store goes first.
#define FABLE_RETAIL_C3DVECTOR_ADD_NAMED_RESULT
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETHANDEDNESS
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_TrollBase.h"
#include "engine/CTCPhysicsBase.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAIBrain.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CTrollBattleDef.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

C3DVector CAIStateGroup_TrollBase::GetEnemyPredictedPos()
{
    CTCPhysicsBase* physics = PEnemy->GetPhysicsTC();
    C3DVector movement = physics->GetLastPosition() - PEnemy->GetPos();
    float predictiveness = 0.0f;
    CDefPointer<const CTrollBattleDef> troll_battle_def;
    if (GetCreature().PeekBaseDef().GetSubDef(&troll_battle_def))
        predictiveness = troll_battle_def->AttackPosPredictiveness;
    C3DVector offset = movement * 10.0f * predictiveness;
    return offset + PEnemy->GetPos();
}
