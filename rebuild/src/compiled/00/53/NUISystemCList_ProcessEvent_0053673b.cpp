// Leaf: ?ProcessEvent@CList@NUISystem@@UAEXW4EEvent@2@@Z
// NUISystem::CList::ProcessEvent(EEvent) -- scroll the list up or down on input events once the input delay has passed, unless the mouse is
//   disabled for a mouse-movement event, the manager is restoring, or this list's definition is not part of a list tree while
//   CList::GPreviousSelected (0x013B8A98) is not empty.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053673B, 184 bytes, `ret 4`; CList's CObserver-in-CList vftable 0x012462BC slot 1 (Ego_r +
//   FableWin ?ProcessEvent@CList@NUISystem@@UAEXW4EEvent@2@@Z), so `this` is the CObserver base at +4 and the primary-vtable calls go through
//   `add esi,-4`.
// Callees: CManager::GetInstance 0x0041E5F2; CManager::GetMouseDisabled (slot 11, +0x2C, 0x0042D4F0); CManager::GetRestoring (FableWin, inline:
//   Restoring +0xA4); CComponent::LoadAndReturnDef (slot 108, +0x1B0); CUIDef::PartOfListTree (+0x20A); the def pointer temporary's release
//   (CDefPointer); CList::ScrollUpProcess (slot 182, +0x2D8) / ScrollDownProcess (slot 183, +0x2DC).
// Shape: the frame-pointer size TU of the siblings ChangePosition 0x00537956 / Update 0x005367F3 (`optimize("y", off)` + `("s", on)`).
// PRIORITY def24 (DEF24, 0x013B8A98 campaign): was a row-local CUIInterface / CObserver / CManager model with the made-up global
//   `NUISystem::g_ComponentList` (a list of CComponent*) for 0x013B8A98 and the self spelt with a made-up `EEventType`; now the shared
//   engine/NUISystem_CList.h (GPreviousSelected, the protected static `1V`, through FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT),
//   engine/NUISystem_CManager.h, engine/NUISystem_CUIDef.h and engine/CDefPointer.h.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT   // NUISystem::CList::GPreviousSelected 0x013B8A98 is the protected static (Ego_d 1V), as landed 0x0048573D / 0x0054AC90 / 0x005367F3
#define FABLE_RETAIL_CMANAGER_GETRESTORING        // FableWin ?GetRestoring@CManager@NUISystem@@QAE_NXZ (inline; Restoring +0xA4)
#define FABLE_RETAIL_STLP_LIST
#include "engine/CDefPointer.h"
#include "engine/C2DVector.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
using namespace NUISystem;

void CList::ProcessEvent(EEvent event)
{
    if (Time - LastInputTime < InputDelay)
        return;
    if (CManager::GetInstance()->GetMouseDisabled() && event == UI_EVENT_MOUSE_MOVEMENT)
        return;
    if (CManager::GetInstance()->GetRestoring())
        return;
    bool ignore = !LoadAndReturnDef()->PartOfListTree && !GPreviousSelected.empty();
    if (ignore)
        return;
    switch (event)
    {
    case UI_EVENT_UP:
        ScrollUpProcess();
        break;
    case UI_EVENT_DOWN:
        ScrollDownProcess();
        break;
    }
}
