// CThingCompare_BestCreatureToAttack::operator()(CThingAICreature* a, CThingAICreature* b) -- the <CThingAICreature> instantiation: pick the better attack target of two: none when neither is alive, the live one when only one is, else the one with the higher compare value
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F6FD0, 110 bytes (`ret 8`).
// Callees: CThingCompare_BestCreatureToAttack::GetCompareValueForThing<CThingAICreature>(CThingAICreature*) @ 0x007F6CB0 (float).
// Identity: a template instantiation of the comparator used by GetPBestThing searches; its caller 0x007F70A5 is GetPBestLeafThing<..., CThingCompare_BestCreatureToAttack, CThingAICreature>, so this is the <CThingAICreature> instantiation (manifest says <CThingCreatureBase>; both callees are labelled GetCompareValueForThing<CThingAICreature>).
// Layout: retail CThing Dead flag = +0x91 bit 0.
// Shape: nested form with separate returns (`return 0` last, `return b` shared by the dead-a and lost-compare arms);
//   IS_THING_ALIVE is a macro `((p) != 0 && !(p)->IsDead())` over an inline CThing::IsDead() (as an inline function VC
//   lays `return 0` inline after the first alive test); the bit mask is kept in al; the second test re-checks a; b is
//   only null-tested before the compare; `valueA > valueB` with valueA spilled (`fcomp ; test ah,5 ; jp`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f6fd0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$?RVCThingAICreature@@@CThingCompare_BestCreatureToAttack@@QBEPAVCThingAICreature@@PAV1@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_TARGET_COMPARE_VALUE_PASS32
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
#define FABLE_RETAIL_TARGET_COMPARE_OPERATOR_PASS32
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHINGFILTER_ENEMYCREATURE_CTOR
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_MANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CTargetingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CTCTurncoat.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCEnemy.h"
#include "engine/NCreatureMode.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerGui.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CTCTargetingAI_Filters.h"
#include "engine/CThingCompare_BestCreatureToAttack.h"
#include "engine/CFilter_Bind2.h"
#ifdef _MSC_VER
#pragma intrinsic(sqrt)
#endif

template CThingAICreature* CThingCompare_BestCreatureToAttack::operator()<CThingAICreature>(CThingAICreature*, CThingAICreature*) const;
