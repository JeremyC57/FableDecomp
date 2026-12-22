// CAIStateGroup_JackDragon::ChooseIntoGroundState() -- from boss phase 2 on, dive into the ground (state 5) with
// Leaf: ?ChooseIntoGroundState@CAIStateGroup_JackDragon@@AAE?AW4EDragonState@1@XZ
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ?ChooseIntoGroundState@CAIStateGroup_JackDragon@@QAEJXZ -> ?ChooseIntoGroundState@CAIStateGroup_JackDragon@@AAE?AW4EDragonState@1@XZ (Ego_r + FableWin)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// the dragon def's percentage chance, else no state change (0).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00950A30, length 239 bytes (+ int3 padding).
// Callees: CDefClassBase::GetSubDef @ 0x008E3300 on the creature's def (+0x70), CVectorMap::LowerBound @ 0x0040F020
// (inlined GetInterface, 0xad = bit 13 of +0x34), CTCBoss::GetBossPhase @ 0x007AED10, the brain world accessor
// @ 0x008FCFC0, CWorld::GetPRandomSeed @ 0x0049D810, GFROR13 @ 0x00497890, the def's virtual slot 1 (+4).
// Shape: a zeroed CDefPointer local filled by GetSubDef first; the boss lookup used unconditionally; the inlined
// world LCG `% 100` converted unsigned -> float and compared with the def's +0x48 chance; the def pointer is
// kept in edi and released on both returns -- VC drops the destructor's null test on the path that has already
// dereferenced it.
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x008E3300 is called under the home row's own name.
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_UPDATESTRAFE_PASS26
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CJACKDRAGONDEF
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CJackDragonDef.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/CJackDragonDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CTCBoss.h"
#include "engine/GFRandom.h"

CAIStateGroup_JackDragon::EDragonState CAIStateGroup_JackDragon::ChooseIntoGroundState()
{
    CDefPointer<const CJackDragonDef> def;
    GetCreature().PeekBaseDef().GetSubDef(&def);
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    if (boss->GetBossPhase() >= 2 && GFRandom(100, GetWorld().GetWorldSeed()) < def->PercentChanceOfFakeLandingSwoop)
        return DRAGON_STATE_INTO_GROUND_SWOOP;
    return DRAGON_STATE_INTO_GROUND;
}
