// CTCTavernTable::SetFood(long seat, CThingObject* food) -- point the seat's intelligent pointer (element of Food) at the food
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B85F0, length 78 bytes. `ret 8`.
// Leaf: ?SetFood@CTCTavernTable@@QAEXJPAVCThingObject@@@Z
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Identity: Ego_r.pdb (0x007B75C0) and FableWin.pdb (0x026F20D0); callers CAIStateGroup_ServeFood::Update 0x009236C0 and OnReplace 0x009239C0,
// CAIStateGroup_EatAtTable::OnReplace 0x0096CFC0, e.g. `SetFood(seat, 0)`. The catalogue's "CVillageTaskCarryCrate::AssignCreatureToTask" is a wrong label.
// Layout: engine/CTCTavernTable.h, Food +0x28 (vector<CIntelligentPointer<CThingObject> >).
// Shape: the temporary CIntelligentPointer<CThingObject> (vtable 0x0125A858) is built first; the vector's start pointer is loaded into esi
// BEFORE GetPItem and the index scaled AFTER it (`lea ecx,[esi+ecx*8]`): STLport `operator[]` as `*(begin() + n)` with an
// inline begin() (a raw pointer member folds the address before the call).
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCTAVERNTABLE_FULL_LAYOUT
#define FABLE_RETAIL_CTCTAVERNTABLE_SETFOOD
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CTCTavernTable.h"

void CTCTavernTable::SetFood(long seat, CThingObject* food)
{
    Food[seat] = CIntelligentPointer<CThingObject>(food);
}
