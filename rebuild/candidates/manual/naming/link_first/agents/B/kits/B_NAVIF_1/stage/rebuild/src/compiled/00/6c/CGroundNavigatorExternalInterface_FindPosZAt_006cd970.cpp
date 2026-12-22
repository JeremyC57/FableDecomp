// CGroundNavigatorExternalInterface::FindPosZAt(const C3DVector& pos, bool) const -- the ground height below a position, without the themes
// Leaf: ?FindPosZAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CD970, 23 bytes, `ret 8`.
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 4; Ego_r.pdb and FableWin.pdb have the name.
// Callee: CThingCreatureBase::GetHeightZBelowAt 0x00666D40; the themes flag is false here and true in 0x006CD990.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEIGHTZBELOW
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CGroundNavigatorExternalInterface.h"

float CGroundNavigatorExternalInterface::FindPosZAt(const C3DVector& pos, bool b) const
{
    return Creature->GetHeightZBelowAt(pos, false, b);
}
