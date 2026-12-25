// CAIStateGroup_VersusScorpionKing::IsRunnable() -- runnable when the creature's live enemy has the scorpion-king creature def type (0x80000): latch the "ARENA_CentrePoint" thing (or the enemy when there is none) as the arena centre, pick a random circling direction (more than 50 of 100) and latch the enemy
// Leaf: ?IsRunnable@CAIStateGroup_VersusScorpionKing@@MAE_NXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00963640, length 456 bytes (+ int3 padding; plain `ret`, virtual slot 11).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface ternary form, interface 8 = bit 8 of +0x20;
//          the miss path reads the never-written slot), the component's virtual slot 29 (+0x74, the current enemy),
//          CDefClassBase::GetSubDef<...> @ 0x00485815 (CDefPointer out-parameter; manifest "GetSubDef<CAbilityDef>" is a
//          folded instantiation), CCharString(const char*, long) @ 0x0099EBF0 / copy ctor @ 0x0099EC30 / ~CCharString
//          @ 0x0099EAE0 (x2), CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000, CThingSearchTools::GetPFirstThing<
//          CThingFilter_HasScriptName, CThing> @ 0x0056D050, CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor
//          @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (temporary vtables 0x01238C6C CIntelligentPointer<CThing>,
//          0x0123E7D8 CIntelligentPointer<CThingCreatureBase>), CAIStateGroupBase::GetPWorld @ 0x008FCFC0 (manifest
//          "CPlayer::GetCurrentMode" is wrong), CWorld::GetWorldSeed @ 0x0049D810, GFROR13 @ 0x00497890; the def's
//          virtual slot 1 on the last release.
// Layout: engine/CAIStateGroup_VersusScorpionKing.h (packed: GoClockwise +0x1c, PArenaCentreThing +0x1d) with the
//          generated header's flattened base modelled as the landed CAIStateGroupBase and PEnemy (+0x14, the base's
//          CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8); CThing PBaseDef +0x70, dead bit +0x91 (retail
//          CThing sits 0x10 below the PDB). The def's +0xAC dword (compared with 0x80000) is not identified.
// Shape: the def is a CDefPointer local (zeroed after the enemy is fetched) filled by a same-TU GetSubDef stand-in (the
//          landed AddWound 0x00757B30 / PickUpGoods 0x00848730 model); the name and filter are named locals in a block
//          and the NEGATED search result is the bool kept in bl across both destructors (`neg ; sbb ; inc`); the target
//          is a ternary `missing ? enemy : centre`; GetPFirstThing gets a same-TU noinline stand-in that does not let
//          the out-pointer's address escape -- with an external declaration VC keeps the out slot alive across the IP
//          temporaries and the frame words shift by 4 (out +0x18 / temps +0x10 instead of retail's shared +0x14).
// Name fix (agentNF5 2026-11-10): CWorld 0x0049D810 is ?GetWorldSeed@CWorld@@QBEPAKXZ (Ego_r.pdb / FableWin.pdb; engine/CWorld.h), was GetPRandomSeed.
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
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSSCORPIONKING_ISRUNNABLE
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
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"
#include "engine/CAIStateGroup_VersusScorpionKing.h"

bool CAIStateGroup_VersusScorpionKing::IsRunnable()
{
    CTCTargetingBase* targeting;
    GetCreature().GetTC(&targeting);
    CThingCreatureBase* enemy = targeting->GetPBestEnemyCreatureForAttack();
    CDefPointer<const CCreatureDef> def;
    if (enemy != 0 && !enemy->IsDead()) {
        if (enemy->PeekBaseDef().GetSubDef(&def) && def->CreatureGroup == 0x80000) {
            CThing* centre;
            bool missing;
            {
                CCharString name("ARENA_CentrePoint");
                CThingFilter_HasScriptName filter(name);
                missing = !PeekThingSearchTools().GetPFirstThing(filter, &centre);
            }
            CThing* target = missing ? enemy : centre;
            PArenaCentreThing = CIntelligentPointer<CThing>(target);
            GoClockwise = GFRandom(100, GetWorld().GetWorldSeed()) > 50;
            PTargetThing = CIntelligentPointer<CThingCreatureBase>(enemy);
            return true;
        }
    }
    return false;
}
