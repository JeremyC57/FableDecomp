// CGroundNavigatorExternalInterface::GetForwardNavigationWidthExtension() const -- `fld dword ptr [0x01241D68] ; ret`
// Leaf: ?GetForwardNavigationWidthExtension@CGroundNavigatorExternalInterface@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CDB10, 7 bytes; vftable 0x0125EC9C slot 22 (retail RTTI .?AVCGroundNavigatorExternalInterface@@).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetForwardNavigationWidthExtension@CGroundNavigatorExternalInterface@@UBEMXZ
//   (Ego_r + FableWin name sets; the slot-22 virtual of engine/CGroundNavigatorExternalInterface.h under
//   FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL), as the landed sibling 0x004DF4A3 (P4A_E3A). Was the free stand-in
//   _CGroundNavigatorExternalInterface_GetForwardNavigationWidthExtension (extern "C", no `this`). The float datum keeps its landed
//   stand-in spelling (?g_value_01241d68@@3MA, 2.5f; the datum lane's to settle).
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CGroundNavigatorExternalInterface.h"
extern float g_value_01241d68;
float CGroundNavigatorExternalInterface::GetForwardNavigationWidthExtension() const { return g_value_01241d68; }
