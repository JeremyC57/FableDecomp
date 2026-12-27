// Leaf: ??0CCreatureAction_BlockBase@@QAE@AAVCThingCreatureBase@@0JJ@Z
// CCreatureAction_BlockBase::CCreatureAction_BlockBase(CThingCreatureBase&, CThingCreatureBase&, long, long) -- base CCombatActionBase(owner, target, actionCode, zeroed CSoundPair), own vtable (0x01275F3C), BlowStrength from the argument, MovementDirection zeroed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855AF0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30
// Shape: init-list members after the vtable store: BlowStrength (+0x114) from the fourth argument, then the three
// zero stores of MovementDirection (+0x120, +0x11c, +0x118 from one zeroed edi: the inline default constructor's
// chained `X = Y = Z = 0.0f`, which evaluates right to left -- an init list X(0),Y(0),Z(0) stores forward and differs).
// Member names from engine/CCreatureAction_BlockBase.h (PDB +0x12c/+0x130; retail CCombatActionBase is 0x114 bytes).
// `ret 10h`: four arguments.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_DIRECTION_MEMBER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockBase.h"
CCreatureAction_BlockBase::CCreatureAction_BlockBase(CThingCreatureBase& owner, CThingCreatureBase& target, long actionCode, long blowStrength)
    : CCombatActionBase(owner, target, actionCode, CSoundPair())
    , BlowStrength(blowStrength)
{
    MovementDirection.Clear();
}
