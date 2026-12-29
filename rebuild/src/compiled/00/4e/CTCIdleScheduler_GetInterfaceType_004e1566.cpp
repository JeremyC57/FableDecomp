// CTCIdleScheduler::GetInterfaceType() const -- the component's interface type: TCI_IDLE_SCHEDULER (211, 0xD3)
// Leaf: ?GetInterfaceType@CTCIdleScheduler@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1566, 6 bytes (`mov eax,D3h; ret`).
// Identity (sweep3 GetInterfaceType family; was "CTCIdleScheduler::vfunc_21"): slot 21 of the CTCIdleScheduler vtable 0x012426C4 (??_7CTCIdleScheduler@@6B@,
//   emitted by the landed constructor 0x004E1537), directly before GetClassTypeName (slot 22); Ego_r/FableWin
//   ?GetInterfaceType@CTCIdleScheduler@@UBE?AW4ETCInterfaceType@@XZ.
// Shared headers (DEF60 2026-12-08, run idle; was a row-local CTCIdleScheduler and an empty ETCInterfaceType with the value as a cast):
//   engine/CTCIdleScheduler.h declares the virtual and the inline StatGetInterfaceType() (TCI_IDLE_SCHEDULER, engine/ETCInterfaceType.h = 211);
//   the body returns it as the landed 0x004DA959 CTCActionUseBase::GetInterfaceType does.
// Size mode: 0x004E1566 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCIdleScheduler.h"

ETCInterfaceType CTCIdleScheduler::GetInterfaceType() const
{
    return StatGetInterfaceType();
}
