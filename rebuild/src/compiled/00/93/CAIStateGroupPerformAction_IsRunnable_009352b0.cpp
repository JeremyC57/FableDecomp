// CAIStateGroup_PerformAction::IsRunnable() -- runnable when the scripted action can fire: a tail jump to CAIStateGroup_ScriptingBase<..>::CanFire 0x00935160
// Leaf: ?IsRunnable@CAIStateGroup_PerformAction@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009352B0, 5 bytes, `jmp 0x00935160` (VC7.1 tail-calls the same-signature thiscall).
// Identity (agent BEH63, the PerformAction unit): slot 11 of retail vftable 0x0128B398 (RTTI .?AVCAIStateGroup_PerformAction@@);
//   ?IsRunnable@CAIStateGroup_PerformAction@@UAE_NXZ (Ego_r + FableWin). The target is ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ
//   (Ego_r + FableWin; protected, non-virtual). Was the free stand-in _CAIStateGroup_PerformAction_IsRunnable jumping to _ForwardTarget_00935160.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
#define FABLE_RETAIL_CAISTATEGROUP_PERFORMACTION
#include "engine/CAIStateGroup_PerformAction.h"

bool CAIStateGroup_PerformAction::IsRunnable()
{
    return CanFire();
}
