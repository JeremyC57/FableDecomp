// CObstacleNavigatorExternalInterface::GetConstantFPS() const -- the game's constant frame rate: `mov eax,[CMainGameComponent::ConstantFPS] ; ret`
// Leaf: ?GetConstantFPS@CObstacleNavigatorExternalInterface@@UBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF48C, 6 bytes; vftable 0x01241D04 slot 17 (retail RTTI .?AVCObstacleNavigatorExternalInterface@@).
// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 is ?ConstantFPS@CMainGameComponent@@1JA (protected static long,
//   engine/CMainGameComponent.h), read through the inline public accessor GetConstantFPS() (Ego_r + FableWin
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ) as retail code outside the class does.
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?GetConstantFPS@CObstacleNavigatorExternalInterface@@UBEJXZ (Ego_r + FableWin
//   name sets; the slot's virtual in engine/CObstacleNavigatorExternalInterface.h, which models the complete table at 0x01241D04). Was the
//   free stand-in _CObstacleNavigatorExternalInterface_GetConstantFPS (extern "C", no `this`); a thiscall body that does not read ecx is
//   the same bytes.
// Size mode: 0x004DF48C is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/CMainGameComponent.h"
#include "engine/CObstacleNavigatorExternalInterface.h"
long CObstacleNavigatorExternalInterface::GetConstantFPS() const { return CMainGameComponent::GetConstantFPS(); }
