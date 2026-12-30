// std::_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::~_List_base() -- STLport 4.6: clear the list out of line (0x004DA1A4), then free the head node
// Leaf: ??1?$_List_base@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB5BB, thiscall, compiled for size.
// Identity: the element is that of the lists in CTCWeaponTrail and in NCreatureHitNotification::CFlash (Ego_r.pdb), whose destructors call it. The name is STLport's;
//   the PDB builds use Dinkumware, which has no _List_base.
#define FABLE_RETAIL_WEAPON_TRAIL_NODE_DEALLOCATE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::_List_base<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry, std::allocator<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> >::~_List_base();
