// CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension() const -- a constant float: `fld dword ptr [0x01241D68] ; ret` (2.5f)
// Leaf: ?GetForwardNavigationWidthExtension@CObstacleNavigatorExternalInterface@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF4A3, 7 bytes; vftable 0x01241D04 slot 22 (retail RTTI .?AVCObstacleNavigatorExternalInterface@@).
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?GetForwardNavigationWidthExtension@CObstacleNavigatorExternalInterface@@UBEMXZ
//   (Ego_r + FableWin name sets; the slot's virtual in engine/CObstacleNavigatorExternalInterface.h, which models the complete table at
//   0x01241D04). Was the free stand-in _CObstacleNavigatorExternalInterface_GetForwardNavigationWidthExtension (extern "C", no `this`); a
//   thiscall body that does not read ecx is the same bytes. The datum 0x01241D68 (2.5f, likely the literal's __real constant) keeps its
//   landed stand-in spelling ?g_value_01241d68@@3MA here; its identity is the datum lane's (agent B).
// Size mode: 0x004DF4A3 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"
extern float g_value_01241d68;
float CObstacleNavigatorExternalInterface::GetForwardNavigationWidthExtension() const { return g_value_01241d68; }
