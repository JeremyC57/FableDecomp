// CTCSingleUserActionPoints::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCSingleUserActionPoints@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E036C, 16 bytes, `ret 4`, slot 22 of the class table 0x01241EAC. Callee: StatGetClassTypeName 0x004D34DA.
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

CCharString CTCSingleUserActionPoints::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
