// CTCSingleUserActionPoints::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCSingleUserActionPoints@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0368, 4 bytes, slot 21 of the class table 0x01241EAC.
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

ETCInterfaceType CTCSingleUserActionPoints::GetInterfaceType() const
{
    return TCI_SINGLE_USER_ACTION_POINTS;
}
