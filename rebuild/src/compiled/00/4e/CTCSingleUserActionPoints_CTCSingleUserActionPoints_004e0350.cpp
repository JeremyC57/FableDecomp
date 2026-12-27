// CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing&) -- the component of a thing
// Leaf: ??0CTCSingleUserActionPoints@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0350, 24 bytes, `ret 4`, compiled for size. Class table: 0x01241EAC (RTTI .?AVCTCSingleUserActionPoints@@).
// Name: FableWin.pdb and Ego_d.pdb.
// Callee: CTCUserActionPointBase::CTCUserActionPointBase 0x007FEC60. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32
#define FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_VTABLE
#define FABLE_RETAIL_CTCSINGLEUSERACTIONPOINTS_FACTORY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCUserActionPointBase.h"

CTCSingleUserActionPoints::CTCSingleUserActionPoints(CThing& thing)
    : CTCUserActionPointBase(thing)
{
}
