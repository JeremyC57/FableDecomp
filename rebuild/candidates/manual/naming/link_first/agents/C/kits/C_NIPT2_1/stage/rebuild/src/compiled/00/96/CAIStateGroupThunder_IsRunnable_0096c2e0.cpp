// CAIStateGroup_Thunder::IsRunnable() -- when the creature's target (interface 8) is a creature: on a fresh hit, latch the "ThunderArenaCentre" thing and count the hit, and once the count reaches the def's threshold latch the target; otherwise latch the target when the creature's interface-0xAD value exceeds the def's limit
// Leaf: ?IsRunnable@CAIStateGroup_Thunder@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096C2E0, length 524 bytes (plain `ret`).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (non-const; interfaces 8 and 0xAD, inlined GetInterface ternary form),
//          interface 8 slot 29 (+0x74, the current target), CDefClassBase::GetSubDef @ 0x008E3240 (CThunderBattleDef: +0x3c, +0x40), FindHitEvent
//          @ 0x0096C250 (labelled CAIStateGroup_JackDragon), CCharString 0x0099EBF0/0x0099EC30/0x0099EAE0,
//          PeekThingSearchTools 0x008FD000, GetPFirstThing<HasScriptName> 0x0056D050, CBaseIntelligentPointer
//          0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10, CIntelligentPointer<CThingCreatureBase>(CThingCreatureBase*) 0x00668B60,
//          interface 0xAD's 0x007AED40 (manifest "CWorld::DrawGetEnvironment" is propagated).
// Shape: the first target pointer is a named local in its own block (with an unnamed temporary VC7.1 merges the two exits that latch the
//          target); VC7.1 itself leaves its constructor out of line there (0x00668B60) and expands the others.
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
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CTHUNDERBATTLEDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CTCBOSS_GETSTRIKESSINCEHITHERO
#define FABLE_RETAIL_CAISTATEGROUP_THUNDER
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThunderBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CTCBoss.h"
#include "engine/CAIStateGroup_Thunder.h"

bool CAIStateGroup_Thunder::IsRunnable()
{
    CTCTargetingBase* targeting;
    GetCreature().GetTC(&targeting);
    CThingCreatureBase* target = targeting->GetPBestEnemyCreatureForAttack();
    if (target == 0 || target->GetType() != 2)   // 2: CThingPlayerCreature::StatGetType()
        return false;
    CDefPointer<const CThunderBattleDef> def;
    GetCreature().PeekBaseDef().GetSubDef(&def);
    if (FindHitEvent()) {
        CThing* arena = 0;
        {
            CCharString name("ThunderArenaCentre", -1);
            PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arena);
        }
        PArenaCentre = CIntelligentPointer<CThing>(arena);
        if (++HitCount == def->NumGetHitsBeforeStormAttack) {
            {
                CIntelligentPointer<CThingCreatureBase> enemy(target);
                PTargetThing = enemy;
            }
            return true;
        }
    }
    CTCBoss* boss;
    GetCreature().GetTC(&boss);
    if (boss->GetStrikesSinceHitHero() > def->NumMissesBeforeStormAttack) {
        PTargetThing = CIntelligentPointer<CThingCreatureBase>(target);
        return true;
    }
    return false;
}
