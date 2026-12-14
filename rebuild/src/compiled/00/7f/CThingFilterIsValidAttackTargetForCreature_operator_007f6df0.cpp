// CThingFilter_IsValidAttackTargetForCreature::operator()(CThing* thing) const -- a valid attack target is perceived (when awareness is checked), an enemy, attackable by a willing creature, not excluded, not on the ignore list, engageable, and a ghost exactly when the attacker is the ghost-exclaiming kind
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F6DF0, length 237 bytes, `ret 4`, bool in al.
// Callees: the aware-of test @ 0x00864600 (`__fastcall` creature, thing, false; `ret 4`; the manifest label is propagated,
//   neighbour of CanCreatureSeeCreature 0x008645E0), the member filters' operator()(CThing*): CThingFilter_EnemyCreature
//   @ 0x006A7550, CThingFilter_IsAICreatureWillingToAttack @ 0x006A7570, CThingFilter_IsNot @ 0x006A76A0,
//   CThingFilter_IsNotList @ 0x006A7EB0, CThingFilter_IsThingAbleToBeEngagedInCombat @ 0x006A7580 (the three 0x006A75xx
//   manifest labels are propagated _Cons_val names), CDefClassBase::GetSubDef<CCreatureDef> @ 0x00485815, the defs'
//   virtual Destroy (slot 1).
// Layout: CThingFilter_IsValidAttackTargetForCreature (Ego_r.pdb, 32 bytes, matches retail): FilterWilling +0, FilterAware
//   +4, FilterNot +8, FilterAbleToBeEngaged +0xc, FilterEnemy +0x10, FilterNotInList +0x14, CheckAwareness +0x1c,
//   IAmAGhostExclaim +0x1d; retail CThing PBaseDef +0x70; retail CCreatureDef AGhostIsWhatIBe +0xe4 (PDB +0xf8).
// Shape: the awareness filter is inline (its creature loaded into ecx); the sub-def is read through the by-value base-def
//   temporary of the landed CTCAnimationComplex::OnCreate (add-ref, GetSubDef, release in one expression) into a
//   CDefPointer out pointer homed in the dead argument slot, copied to a local and released by hand on each exit
//   (null-tested only on the success exit); the ghost rule is two separate mismatch tests. GetSubDef has a same-TU
//   out-slot-only stand-in body; the six filter tests are one `||` condition, so every early exit shares the first
//   ghost exit's `pop edi ; xor al,al ; pop esi ; ret 4` tail.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   agentNF15: the pointee is held non-const whatever T is (engine/CDefPointer.h stores CDefPointeeBase*), so the
//   CDefPointer<const T> out slots of the const def lookups keep the landed member code.
//   Stand-in body (the real one is out of line in retail): it writes the out slot only, so VC7.1 knows the def
//   pointer's address does not escape the call (the landed 0x00848730 idiom).
//   Naming (NF570, 2026-12-01): two member-filter calls take their PDB spellings (engine/CThingFilter_IsNot.h and
//   engine/CThingFilter_EnemyCreature.h declare them; row-local respell, NF544-1): ??RCThingFilter_IsNot@@QBE_NABVCThing@@@Z
//   0x006A76A0 (was ??RCThingFilter_IsNot@@QBE_NPBVCThing@@@Z) and ??RCThingFilter_EnemyCreature@@QBE_NABVCThing@@@Z 0x006A7550
//   (was ??RCThingFilter_EnemyCreature@@QBE_NPAVCThing@@@Z): the reference passes the same pointer.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f6df0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_IsValidAttackTargetForCreature@?A0xca0d66cb@@QBE_NABVCThingCreatureBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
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
#define FABLE_RETAIL_TARGETINGAI_FILTER_PREDICATE_PASS32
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

