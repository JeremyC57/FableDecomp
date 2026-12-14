// CThingCompare_BestCreatureToAttack::GetCompareValueForThing<CThingCreatureBase>(CThingCreatureBase* thing) const -- attack-target score: 1 / (sqrt(2D distance) + 1), weighted for the player, non-combatants, the targeter's last attacker and the current best target
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F6CB0, length 179 bytes, `ret 4`, float in st0. Byte-identical to
//   the sibling instantiation at 0x007F6BF0. Both catalog rows say <CThingAICreature>; the two callers are the
//   operator()<T> pair at 0x007F6F20/0x007F6FD0, so one row is the <CThingCreatureBase> instantiation (this file
//   takes that one; which address is which T is not provable from the bytes).
// Callees: CThing::GetPos @ 0x004C73D0, CThingCreatureBase::IsPlayer (vtable slot 77, +0x134),
//   CThingCreatureBase::IsInMeleeAsAttacked @ 0x00662430 (asks the world's combat manager; manifest label
//   "C3DAnimationBlendState::AddCombinationBlend" is propagated), CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
// Float pool: 0x0122DED8 = 1.0f (both the `fadd` and the `fdivr`).
// Layout: CThingCompare_BestCreatureToAttack (Ego_r.pdb, 24 bytes): Targeter +0x00, PCurrentBestTargetForAttack
//   +0x04, PreferPlayerWeight +0x08, PreferNonCombatantsWeight +0x0c, PreferLastAttackerWeight +0x10,
//   PreferCurrentBestEnemyWeight +0x14. Retail CThing: ThingTypeFlags +0x6c (THING_TYPE bit 3 = AI creature);
//   retail CThingCreatureBase PLastAttackedByCreature +0xf4 (PDB +0x110; the engine header carries PDB offsets,
//   so the thing classes are modelled locally).
// Shape: the creature cast is the THING_TYPE test (`(flags & mask) == mask` narrowed to `test al,8`) into a
//   zero-initialised local; the 2D delta is a C2DVector local whose length VC keeps on the x87 stack (the dead
//   components are popped with `fstp st(2) ; fstp st(0)`), the square terms come Y first; the score is a named
//   float local spilled into the dead argument slot across the virtual call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f6cb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$GetCompareValueForThing@VCThingAICreature@@@CThingCompare_BestCreatureToAttack@@QBEMAAVCThingAICreature@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_TARGET_COMPARE_VALUE_PASS32
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CTHINGCREATUREBASE_ISINMELEEASATTACKED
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

template float CThingCompare_BestCreatureToAttack::GetCompareValueForThing<CThingAICreature>(CThingAICreature&) const;
