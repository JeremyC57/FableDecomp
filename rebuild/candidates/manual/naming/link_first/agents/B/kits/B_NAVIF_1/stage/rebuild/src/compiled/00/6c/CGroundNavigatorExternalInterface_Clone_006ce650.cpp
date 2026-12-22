// CGroundNavigatorExternalInterface::Clone() const -- a new copy of the navigator interface
// Leaf: ?Clone@CGroundNavigatorExternalInterface@@UBEPAVCNavigatorExternalInterface@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CE650, 31 bytes.
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (RTTI), slot 24; Ego_r.pdb and FableWin.pdb have the name.
// Callees: operator new 0x00BFEA1A (12 bytes, null-checked), the copy constructor 0x006CE670.
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_COPY_CTOR
#include "engine/CGroundNavigatorExternalInterface.h"

CNavigatorExternalInterface* CGroundNavigatorExternalInterface::Clone() const
{
    return new CGroundNavigatorExternalInterface(*this);
}
