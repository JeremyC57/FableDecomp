// CTCTavernBar::FreeSlot(long) -- hands the action point back to the named action points of the bar
// Leaf: ?FreeSlot@CTCTavernBar@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BA4F0. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound (the lookup of the component), CTCUserActionPointBase::SetActionPointAsFree 0x007FEF40.
// Shape: the pointer to the component is not set when the bar has none.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCNAMEDUSERACTIONPOINTS
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_SETFREE
#define FABLE_RETAIL_CTCTAVERNBAR_FREESLOT_DECL
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCNamedUserActionPoints.h"
#include "engine/CTCTavernBar.h"

void CTCTavernBar::FreeSlot(long index)
{
    CTCNamedUserActionPoints* points;
    GetParentThing().GetTC(TCI_NAMED_USER_ACTION_POINTS, &points);
    points->SetActionPointAsFree(index);
}
