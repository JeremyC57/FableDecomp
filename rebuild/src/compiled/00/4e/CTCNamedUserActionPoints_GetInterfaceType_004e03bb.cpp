// CTCNamedUserActionPoints::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCNamedUserActionPoints@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E03BB, 4 bytes, slot 21 of the class table 0x01241F24.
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

ETCInterfaceType CTCNamedUserActionPoints::GetInterfaceType() const
{
    return TCI_NAMED_USER_ACTION_POINTS;
}
