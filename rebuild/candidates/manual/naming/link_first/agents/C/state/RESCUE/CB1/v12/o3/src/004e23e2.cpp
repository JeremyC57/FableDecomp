// CTCSingleUserActionPoints::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCSingleUserActionPoints@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E23E2, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004E0350.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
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
#include "engine/CTCUserActionPointBase.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCSingleUserActionPoints::Alloc(CThing& thing)
{
    return new CTCSingleUserActionPoints(thing);
}
