// Leaf: ??0CCreatureAction_JumpOutFromCover@@QAE@AAVCThingCreatureBase@@0ABVC3DVector@@@Z
// Flags:
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
#define FABLE_RETAIL_MOVE_FROM_COVER_PASS30
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CSoundPair.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JumpOutFromCover.h"

// wfm4 COVER (2026-12-02, one definition): the row no longer defines FABLE_RETAIL_JUMP_OUT_FROM_COVER_OWNER_PASS30, which made this object
//   define the constructor out of line as a NoDuplicates COMDAT while every other user of the header (the new row
//   CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition 0x0097A1B0, whose call at 0x0097A546 is retail's) emits the header's inline body
//   as pick-any: LNK2005 when both link. The body is now the one inline definition in engine/CCreatureAction_JumpOutFromCover.h (the same
//   text this row had), and the reference below makes VC7.1 emit it here as a pick-any COMDAT (GOTCHAS nf86 / nf88; the 0x00B9C110 form).
namespace {
// Fidelity: scaffolding, not retail: constructs one action from the header's inline constructor so this object emits the constructor out of
// line as a pick-any COMDAT (retail's 0x0097B3F0, called by MoveFromCoverToFiringPosition 0x0097A1B0). Internal to this TU; never called.
void ReferenceJumpOutFromCoverCtor(CThingCreatureBase& creature, CThingCreatureBase& target, const C3DVector& direction)
{
    CCreatureAction_JumpOutFromCover action(creature, target, direction);
}
}
