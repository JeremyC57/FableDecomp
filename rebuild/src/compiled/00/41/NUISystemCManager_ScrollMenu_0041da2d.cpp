// NUISystem::CManager::ScrollMenu(long count) -- scroll the listening viewport by `count` steps through the right-stick events (unless its scroll bar is being dragged), else move the front previously-selected list by 25 units a step
// Leaf: ?ScrollMenu@CManager@NUISystem@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041DA2D, 240 bytes, /Os with frame pointers (the row's two optimize pragmas), `ret 4`.
// Identity: Ego_r.pdb 0x0042E616 / FableWin.pdb 0x01B10A14 ?ScrollMenu@CManager@NUISystem@@QAEXJ@Z (public; engine/NUISystem_CManager.h
//   FABLE_RETAIL_CMANAGER_SCROLLMENU).
// Globals: 0x013B8AAC = Ego_d's protected static ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A (one PDB set) through
//   FableWin.pdb's inline static accessor GetPViewportListeningToMouse (engine/NUISystem_CScrollingViewport.h
//   FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE); 0x013B8A98 = the STLport list
//   ?GPreviousSelected@CList@NUISystem@@1V?$list@PAVCList@NUISystem@@V?$allocator@..@std@@@std@@A (Ego_d protected static) through FableWin's
//   public accessor GetPreviousSelected (engine/NUISystem_CList.h FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT): begin() / end() compare
//   (`mov eax,[013B8A98h] ; mov ecx,[eax] ; cmp ecx,eax`), the head reloaded for front() after the virtual calls.
// Virtuals (shared-header slots, displacements equal to retail): CScrollingViewport::GetScrollingSpeed slot 144 (+0x240),
//   CDraggable::IsDragged slot 150 (+0x258, engine/NUISystem_CScrollBar.h) through FableWin's GFDebugPDynamicCast<CComponent*, CDraggable*>
//   (a static_cast in the release build), CList::GetScrollBar (+0x2BC), CComponent::ChangeTargetPositionDelta slot 33 (+0x84),
//   CObservable::SetEvent slot 0. CManager::DescriptionScrollingOffset +0xC4. Events: UI_EVENT_RIGHT_STICK_UP 6 / _DOWN 7.
// Shape: the scroll-bar test splits the viewport arm into two copies of the same count-signed scroll (as retail lays them out).
// PRIORITY def7 / def8 (DEF18, 0x013B8A98 / 0x013B8AAC campaign run 2): was row-local CComponent / CScrollingViewport / CManager PMF-table
//   models over the made-up globals NUISystem::g_pActiveScrollingViewport and NUISystem::g_ActiveListHead (and slot 33 called
//   "ChangePositionDelta"); now the shared NUISystem headers. The STLport / header includes sit before the two optimize pragmas, so the
//   inline list / iterator COMDATs build /O2 /Oy as retail's copies (the _List_iterator_base ctor 0x0041C780, operator!= 0x0041C7C0).
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_CMANAGER_SCROLLMENU
#define FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CScrollBar.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
void NUISystem::CManager::ScrollMenu(long count)
{
    CScrollingViewport* viewport = CScrollingViewport::GetPViewportListeningToMouse();
    if (viewport) {
        if (viewport->GetPScrollBar()) {
            if (GFDebugPDynamicCast(viewport->GetPScrollBar(), (CDraggable*)0)->IsDragged())
                return;
            if (count > 0) {
                DescriptionScrollingOffset = count * viewport->GetScrollingSpeed();
                SetEvent(UI_EVENT_RIGHT_STICK_UP);
                DescriptionScrollingOffset = -1.0f;
            } else {
                count = -count;
                DescriptionScrollingOffset = count * viewport->GetScrollingSpeed();
                SetEvent(UI_EVENT_RIGHT_STICK_DOWN);
            }
        } else {
            if (count > 0) {
                DescriptionScrollingOffset = count * viewport->GetScrollingSpeed();
                SetEvent(UI_EVENT_RIGHT_STICK_UP);
                DescriptionScrollingOffset = -1.0f;
            } else {
                count = -count;
                DescriptionScrollingOffset = count * viewport->GetScrollingSpeed();
                SetEvent(UI_EVENT_RIGHT_STICK_DOWN);
            }
        }
    } else {
        std::list<CList*>& previous = CList::GetPreviousSelected();
        std::list<CList*>::iterator first = previous.begin();
        if (first != previous.end()) {
            CComponent* bar = (*first)->GetScrollBar();
            if (bar && GFDebugPDynamicCast(bar, (CDraggable*)0)->IsDragged())
                return;
            C2DVector delta(0.0f, count * 25.0f);
            previous.front()->ChangeTargetPositionDelta(delta, 0.0f, false);
        }
    }
}
