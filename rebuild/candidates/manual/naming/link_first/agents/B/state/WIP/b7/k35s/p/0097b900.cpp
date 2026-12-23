// CAIStateGroup_ScorpionKing::IsRunnable() -- latch the "ScorpionArenaCentre" thing as the arena centre; runnable when the creature's current enemy is visible to it, which it then latches, snapshots its own health for the tail strike and registers as a combatant
// Leaf: ?IsRunnable@CAIStateGroup_ScorpionKing@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097B900, length 410 bytes (plain `ret`, virtual slot 11).
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / copy ctor @ 0x0099EC30 / ~CCharString @ 0x0099EAE0 (x2),
//          CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, CThingSearchTools::GetPFirstThing<
//          CThingFilter_HasScriptName, CThing> @ 0x0056D050, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor
//          @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (temporary vtables 0x01238C6C CIntelligentPointer<CThing>,
//          0x0123E7D8 CIntelligentPointer<CThingCreatureBase>), CVectorMap::LowerBound const @ 0x004365B0 (inlined
//          GetInterface ternary form, interface 8; the miss path reads the never-written key slot), the component's
//          virtual slot 29 (+0x74, the current enemy), CanCreatureSeeCreature @ 0x008645E0 (`__fastcall`; manifest
//          "BeginInputLoading" is wrong), CAIStateGroupBase::GetPWorld @ 0x008FCFC0, CCombatManager::RegisterCombatant
//          @ 0x006EDC50.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // the deleting destructor of CIntelligentPointer<CThingCreatureBase> as its home 0x004D6915 (size)
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CCombatManager.h"
#include "engine/NCreatureAI.h"
#include "engine/CAIStateGroup_ScorpionKing.h"

bool CAIStateGroup_ScorpionKing::IsRunnable()
{
    CThing* parena_centre = 0;
    {
        CCharString name("ScorpionArenaCentre");
        PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &parena_centre);
    }
    PArenaCentre = CIntelligentPointer<CThing>(parena_centre);
    const CTCTargetingBase* ptc_targeting;
    GetCreature().PeekTC(&ptc_targeting);
    CThingCreatureBase* penemy = ptc_targeting->GetPBestEnemyCreatureForAttack();
    if (penemy) {
        if (NCreatureAI::IsAwareOfThing(&GetCreature(), penemy, false)) {
            PEnemy = CIntelligentPointer<CThingCreatureBase>(penemy);
            HealthAtLastTailStrike = GetCreature().GetHealth();
            GetWorld().GetCombatManager().RegisterCombatant(GetCreature(), *PEnemy.Get(), true);
            return true;
        }
        PEnemy = CIntelligentPointer<CThingCreatureBase>(0);
    }
    return false;
}
