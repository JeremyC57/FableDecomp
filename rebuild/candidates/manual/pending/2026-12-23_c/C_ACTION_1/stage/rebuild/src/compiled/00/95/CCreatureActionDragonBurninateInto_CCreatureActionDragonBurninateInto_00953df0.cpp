// CCreatureAction_DragonBurninateInto::CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto&) -- copy constructor: base CCombatActionBase(other), own vtable, then the burn path fields member by member
// Leaf: ??0CCreatureAction_DragonBurninateInto@@QAE@ABV0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953DF0, length 177 bytes (+ int3 padding), `ret 4`. Vtable 0x01294374. Called by the
// landed Clone 0x00953DC0.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0, std::vector<C3DVector> copy constructor 0x006F0810.
// Shape: `other` rides in edi; the vtable store follows the base copy, then the members in declaration order through rotating
// registers (as the landed CCreatureAction_CastAssassinRush copy constructor 0x008CEF50).
// Layout: PDB header + 0x18 = retail offsets.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONBURNINATEINTO_COPY_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTION_DRAGONBURNINATEINTO
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONBURNINATEINTO
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonBurninateInto.h"
CCreatureAction_DragonBurninateInto::CCreatureAction_DragonBurninateInto(const CCreatureAction_DragonBurninateInto& other)
    : CCombatActionBase(other)
    , PreviousPoint(other.PreviousPoint)
    , MovementPoints(other.MovementPoints)
    , BurnStart(other.BurnStart)
    , BurnStop(other.BurnStop)
    , FlameStartPos(other.FlameStartPos)
    , FlameEndPos(other.FlameEndPos)
{
}

namespace {
void ReferenceDestructor(CCreatureAction_DragonBurninateInto& action) { action.CCreatureAction_DragonBurninateInto::~CCreatureAction_DragonBurninateInto(); }   // unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
