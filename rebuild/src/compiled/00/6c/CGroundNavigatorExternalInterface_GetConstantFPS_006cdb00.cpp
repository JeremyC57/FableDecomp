// CGroundNavigatorExternalInterface::GetConstantFPS() const -- the game's constant frame rate: `mov eax,[CMainGameComponent::ConstantFPS] ; ret`
// Leaf: ?GetConstantFPS@CGroundNavigatorExternalInterface@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CDB00, 6 bytes; vftable 0x0125EC9C slot 17 (retail RTTI .?AVCGroundNavigatorExternalInterface@@).
// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 is ?ConstantFPS@CMainGameComponent@@1JA (protected static long,
//   engine/CMainGameComponent.h), read through the inline public accessor GetConstantFPS() (Ego_r + FableWin
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ) as retail code outside the class does.
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?GetConstantFPS@CGroundNavigatorExternalInterface@@UBEJXZ (Ego_r + FableWin
//   name sets; the slot-17 virtual of engine/CGroundNavigatorExternalInterface.h under FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL),
//   as the landed sibling 0x004DF48C (CObstacleNavigatorExternalInterface, P4A_E3A). Was the free stand-in
//   _CGroundNavigatorExternalInterface_GetConstantFPS (extern "C", no `this`); a thiscall body that does not read ecx is the same bytes.
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "engine/CMainGameComponent.h"
#include "engine/CGroundNavigatorExternalInterface.h"
long CGroundNavigatorExternalInterface::GetConstantFPS() const { return CMainGameComponent::GetConstantFPS(); }
