// CTCNamedUserActionPoints::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCNamedUserActionPoints@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E23FF, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x004E0398.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS_LIFETIME_PASS27
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS_FACTORY
#define FABLE_RETAIL_NAMED_ACTION_POINTS_CREATE_PASS32
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCNamedUserActionPoints.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCNamedUserActionPoints::Alloc(CThing& thing)
{
    return new CTCNamedUserActionPoints(thing);
}
