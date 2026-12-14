// CBrainOutput::SetAsPerformAction(const CCreatureActionBase& action) -- mark the brain output as performing an action (Types bit 8) and
// keep a clone of the action (PAction, +0x20)
// Leaf: ?SetAsPerformAction@CBrainOutput@@QAEXABVCCreatureActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00860130, 32 bytes, thiscall `ret 4`; its caller is 0x0094B253 (a stack CBrainOutput, the action
//   by address).
// Identity (NF83, round 7, q11020 binder + own name): Ego_d.pdb carved function CBrainOutput::SetAsPerformAction
//   (creature_mode_helpers.obj, debug length 51; ghidra_out/egod_carved_functions.tsv), whose parameter `action` has the same type
//   index (0x2304c, read with egod_locals.py) as NCreatureMode::CModeSleepBed::RemoveModeWithAction's, i.e. the Ego_r.pdb
//   `const CCreatureActionBase&`; the body is the brain-output form landed rows inline as SetAction (Types |= 8; PAction.Reset(Clone())).
//   Ego_r.pdb CBrainOutput: Types +0, LookFlags +4, NavigationInput +8, PAction +0x20 (CCountedPointer<CCreatureActionBase>).
//   The name is Ego_d-only (neither Ego_r nor FableWin keeps it): one PDB source plus the body and layout. Was catalogued as a
//   third NCreatureMode::CModeSitBase::RemoveModeWithAction (a free __fastcall stand-in over CModeSitBase / CSubObject models).
// Callees: the action's virtual Clone (slot 11, +0x2C), CCountedPointer<CCreatureActionBase>::Reset 0x00668D90.
// CBrainOutput has no shared header: the minimal local model below has the Ego_r.pdb members up to PAction.
// Flags: /O2 /Oy /W3
// Coordinator fix (pass 33 rows kit g14, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?SetAsPerformAction@CBrainOutput@@QAEXABVCCreatureActionBase@@@Z
//   once per user as a pick-any COMDAT; this row defined it strongly, so Codex pass 33 row 0x009397E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its whole prelude below, comments
//   dropped) and emits the one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; the g05 form).
//   Was: a row-local model and strong definition (26 lines).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CBRAINOUTPUT_PERFORM_ACTION_RESET_PASS32
#define FABLE_RETAIL_CSOUNDPAIR_ORIGINAL_CTORS
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_SOUNDARG
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREACTION_GETUPFROMSITTING_RTTI_DECLS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#include "fable_game.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CCreatureAction_GetUpFromSitting.h"
#include "engine/campfire_types.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/GFROR13.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00860130 is that out-of-line copy). Internal to this TU; never called.
typedef void (CBrainOutput::*OwnerFn)(const CCreatureActionBase&);
OwnerFn ReferenceOwner() { return &CBrainOutput::SetAsPerformAction; }
}
