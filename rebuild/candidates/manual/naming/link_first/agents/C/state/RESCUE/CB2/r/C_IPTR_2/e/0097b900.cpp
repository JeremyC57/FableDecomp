// CAIStateGroup_ScorpionKing::IsRunnable() -- latch the "ScorpionArenaCentre" thing as the arena centre; runnable when the creature's current enemy is visible to it, which it then latches, snapshots its own health for the tail strike and registers as a combatant
// Leaf: ?IsRunnable@CAIStateGroup_ScorpionKing@@MAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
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
// Layout: Ego_r.pdb CAIStateGroup_ScorpionKing with the retail 12-byte STLport vector (TrapThings +0x1c, so
//          bIsRangeAttack +0x28, ChargeCount +0x2c, PEnemy +0x30, EnemyKnockDownFrame +0x38, HealthAtLastTailStrike +0x3c
// Shape: the arena search's out-pointer is initialised to 0 and the name is a named CCharString in a block (the filter
//          is a temporary copied from it); GetPFirstThing gets a same-TU noinline stand-in that does not let the out
//          pointer's address escape -- with an external declaration VC loads the arena pointer into edi before the name
//          destructor and the IP base ctor (and the frame grows by 4), retail reloads it after.
// Name fix (agentNF6 2026-11-10): NCreatureAI::IsAwareOfThing 0x008645E0 is ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (Ego_r.pdb / FableWin.pdb), was a free CanCreatureSeeCreature(const CThing*, const CThing*, bool).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/NCreatureAI.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CAIStateGroup_ScorpionKing.h"

bool CAIStateGroup_ScorpionKing::IsRunnable()
{
    CThing* arena = 0;
    {
        CCharString name("ScorpionArenaCentre", -1);
        PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arena);
    }
    PArenaCentre = CIntelligentPointer<CThing>(arena);
    CTCTargetingBase* targeting;
    GetCreature().GetTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    if (enemy != 0) {
        if (NCreatureAI::IsAwareOfThing(&GetCreature(), enemy, false)) {
            PEnemy = CIntelligentPointer<CThingCreatureBase>(enemy);
            HealthAtLastTailStrike = GetCreature().GetHealth();
            CThingAICreature& creature = GetCreature();
            GetWorld().GetCombatManager().RegisterCombatant(creature, *PEnemy.Get(), true);
            return true;
        }
        PEnemy = CIntelligentPointer<CThingCreatureBase>(0);
    }
    return false;
}
