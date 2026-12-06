// Leaf: ?ChangePosition@CList@NUISystem@@UAEXABVC2DVector@@M_N@Z
// NUISystem::CList::ChangePosition(const C2DVector& position, float time, bool immediate) -- move the list: when the list's definition
//   uses a view area (CUIDef::UseViewArea +0x220) the target is first limited by CanMove (slot 110); then the base component move and the
//   three layout refreshes ComputeChildrenVisibility (slot 185), ComputeScrollBarZoom (187), ComputeScrollBarPosition (186).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00537956, length 159 bytes, `ret 0Ch`. CList vftable 0x012462E4 slot 31 (Ego_r + FableWin).
// Callees: LoadAndReturnDef (slot 108, +0x1B0; CDefPointer<const CUIDef> by hidden pointer), CanMove (slot 110, +0x1B8, a C2DVector by
//   hidden pointer), NUISystem::CComponent::ChangePosition @ 0x0052E9C0 (direct base call), slots 185 (+0x2E4), 187 (+0x2EC), 186 (+0x2E8):
//   the CList vftable slots 185-187 are 0x005379F5 ComputeChildrenVisibility, 0x0053B0BF ComputeScrollBarPosition, 0x0053664C
//   ComputeScrollBarZoom (rtti-vtables-full.tsv).
// Shape: the frame-pointer size TU of the sibling CanMove 0x00537776 (`optimize("y", off)` + `("s", on)`: `leave`, `fld ; push ecx ;
//   fstp [esp]`); the def pointer temporary lands in the dead argument slot and its null-tested release follows the flag read into bl.
// PRIORITY def21 (DEF20): was a row-local CComponent / CList model (the base ChangePosition declared non-virtual, QAE, through the
//   reloc_bindings binder line ?ChangePosition@CComponent@NUISystem@@QAEXABVC2DVector@@M_N@Z -> 0x0052E9C0; made-up GetOwner /
//   TransformPosition / RefreshLayout / RefreshChildren / RefreshScrollBars slot names); now the shared engine/NUISystem_CList.h,
//   engine/NUISystem_CUIDef.h and engine/CDefPointer.h.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#include "engine/CDefPointer.h"
#include "engine/C2DVector.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CList.h"
using namespace NUISystem;

void CList::ChangePosition(const C2DVector& position, float time, bool immediate)
{
    C2DVector target(position);
    if (LoadAndReturnDef()->UseViewArea)
        target = CanMove(position);
    CChangingStateComponent::ChangePosition(target, time, immediate);
    ComputeChildrenVisibility();
    ComputeScrollBarZoom();
    ComputeScrollBarPosition();
}
