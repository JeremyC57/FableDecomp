// CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing&) -- the component of a thing
// Leaf: ??0CTCNamedUserActionPoints@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0398, 35 bytes, `ret 4`, compiled for size. Class table: 0x01241F24 (RTTI .?AVCTCNamedUserActionPoints@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCUserActionPointBase::CTCUserActionPointBase 0x007FEC60. The deleting destructor is the compiler's own; its row is this source.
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
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCNamedUserActionPoints.h"

CTCNamedUserActionPoints::CTCNamedUserActionPoints(CThing& thing)
    : CTCUserActionPointBase(thing)
{
}
#pragma optimize("", on)   // the copies of ~vector<CCharString> 0x00414EA0 are the ones of units compiled for speed
