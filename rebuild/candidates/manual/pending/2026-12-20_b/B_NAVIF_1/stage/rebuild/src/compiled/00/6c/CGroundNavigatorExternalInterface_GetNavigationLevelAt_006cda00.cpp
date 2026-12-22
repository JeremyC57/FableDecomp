// CGroundNavigatorExternalInterface::GetNavigationLevelAt(const C3DVector& pos) const -- the creature's navigation level at a position
// Leaf: ?GetNavigationLevelAt@CGroundNavigatorExternalInterface@@UBEJABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDA00, 8 bytes: `mov ecx,[ecx+4] ; jmp 0x00661D20` (a tail call that passes the argument on).
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 16; Ego_r.pdb and FableWin.pdb have the name.
// Callee: CThingCreatureBase::GetNavigationLevelAt 0x00661D20.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGroundNavigatorExternalInterface.h"

long CGroundNavigatorExternalInterface::GetNavigationLevelAt(const C3DVector& pos) const
{
    return Creature->GetNavigationLevelAt(pos);
}
