// CThingSearchTools::GetPBestLeafThing(const TFilter& filter, const TCompare& compare, TThing** out) [TFilter = CFilter_Bind2<CThingFilter_In2DRange, anonymous-namespace CThingFilter_IsValidAttackTargetForCreature>, TCompare = CThingCompare_BestCreatureToAttack, TThing = CThingAICreature] -- the best creature to attack among the scan-visible AI creatures (type list 1) in 2D range that are valid attack targets
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F7040, 135 bytes (+ int3 padding to 144) (`ret 0Ch`).
// Callees: PeekTypeList 0x0049C780, CThingFilter_In2DRange 0x006A76B0, CThingFilter_IsValidAttackTargetForCreature 0x007F6DF0, CThingCompare_BestCreatureToAttack::operator()<T> 0x007F6FD0.
// Model: CThingSearchTools from engine/CThingSearchTools.h (`this` is only passed through to the list getter);
// CThing is a local retail-layout model; the filters and comparators are local models (Ego_r.pdb members),
// called out of line with the thing by reference; the CFilter_BindN / CFilter_Not hold their filters by reference.
// Shape: the template body of the landed siblings (0x00936950 GetPBestLeafThing, GetPBestThing re-reading `*it`).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   ---- CThing (retail layout; Ego_r.pdb offsets in brackets) -------------------------------------
//   Retail CThing sits 0x10 below the PDB from ThingTypeFlags on: ThingTypeFlags +0x6c [PDB +0x7c], the state
//   bit byte +0x91 [PDB +0xa1] = Dead 0x01, IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
//   CThing::IsIncludedInThingScans (out of line at 0x0048BC40), inlined here.
//   The type test: the mask is copied into a local first, so VC7.1 folds `x & 0` for CThing late
//   and keeps retail's `xor al,al ; jne` (a constant enum operand folds the whole test away).
//   std::list<CThing*> (STLport: the node pointer at +0, node = next, prev, value).
//   Best scan-visible thing of TThing's own type list that passes the filter.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f7040 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$GetPBestLeafThing@V?$CFilter_Bind2@VCThingFilter_In2DRange@@VCThingFilter_IsValidAttackTargetForCreature@?A0xca0d66cb@@@@VCThingCompare_BestCreatureToAttack@@VCThingAICreature@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_In2DRange@@VCThingFilter_IsValidAttackTargetForCreature@?A0xca0d66cb@@@@ABVCThingCompare_BestCreatureToAttack@@PAPAVCThingAICreature@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TARGETINGAI_FILTER_LINK_PASS33
#define FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32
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
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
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

typedef CFilter_Bind2<CThingFilter_In2DRange,CThingFilter_IsValidAttackTargetForCreature> AttackFilter;
template bool CThingSearchTools::GetPBestLeafThing<AttackFilter,CThingCompare_BestCreatureToAttack,CThingAICreature>(
    const AttackFilter&,const CThingCompare_BestCreatureToAttack&,CThingAICreature**) const;
