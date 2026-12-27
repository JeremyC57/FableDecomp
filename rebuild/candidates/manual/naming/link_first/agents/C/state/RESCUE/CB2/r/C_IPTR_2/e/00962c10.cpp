// Leaf: ?IsRunnable@CAIStateGroup_VersusRockTroll@@MAE_NXZ
// CAIStateGroup_VersusRockTroll::IsRunnable() -- runnable against a live enemy whose definition carries an ability
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// sub-def of one of two creature groups (CCreatureDef::CreatureGroup 0x10000 / 0x8000); latch the enemy and flip a coin (> 50 of
// 100) for the direction of the circling (GoClockwise).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00962C10, length 309 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface, type 8, ternary form into ecx for the
// component's virtual slot 29 +0x74 GetEnemy), CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*)
// @ 0x00485815 on the enemy's def (+0x70), CAIStateGroupBase::GetWorld @ 0x008FCFC0, CWorld::GetPRandomSeed
// @ 0x0049D810, GFROR13 @ 0x00497890, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor (vtable 0x0123E7D8), the
// ability def's virtual slot 1 (destroy on the last release).
// Shape: GetSubDef<CCreatureDef> keeps its own size-optimised out-of-line body in this object (engine/CDefClassBase_GetSubDef.h), so VC7.1
// keeps the def in a register; its destructor releases it.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSROCKTROLL_R1_DECLS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/GFRandom.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/CAIStateGroup_VersusRockTroll.h"

bool CAIStateGroup_VersusRockTroll::IsRunnable()
{
    CTCTargetingBase* targeting;
    GetCreature().GetTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    CDefPointer<const CCreatureDef> def;
    if (enemy && !enemy->IsDead()) {
        if (enemy->PeekBaseDef().GetSubDef(&def) && (def->CreatureGroup == 0x10000 || def->CreatureGroup == 0x8000)) {
            GoClockwise = GFRandom(100, GetWorld().GetWorldSeed()) > 50;
            PTargetThing = CIntelligentPointer<CThingCreatureBase>(enemy);
            return true;
        }
    }
    return false;
}
