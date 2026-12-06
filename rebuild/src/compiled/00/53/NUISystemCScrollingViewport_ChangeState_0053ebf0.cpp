// NUISystem::CScrollingViewport::ChangeState(unsigned long) -- (un)register the viewport and its scroll bars as front-end observers on activate/deactivate
// Leaf: ?ChangeState@CScrollingViewport@NUISystem@@UAEXK@Z
// Retail 0x0053EBF0, 336 bytes, ret 4. Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), the manager's
// AddObserver (slot 2, +0x08) / RemoveObserver (slot 5, +0x14), CObserver::ObserveEvent (slot 3, +0x0C, virtual here),
// CChangingStateComponent::ChangeState 0x0052CF40. Global: the active scrolling viewport 0x013B8AAC.
// Layout: as the landed ??_G 0x0053FC30 / ctor 0x0053F120 -- three bases (primary +0, CObserver +4, interface +0x18),
// PScrollBar +0x188, PScrollBarOutside +0x18C (components whose CObserver base is also at +4).
// Shape: a plain switch (VC's `sub 0 ; dec ; sub 2` chain, default arm inline after the tests); passing `this` to the
// manager converts to the CObserver base with VC's null test (`test esi,esi ; lea edi,[esi+4] / xor edi,edi`), the
// scroll-bar pointers' conversions fold into their `if` tests; state 0 is constant-propagated into the base call; the
// last ObserveEvent of the activate arm becomes a `jmp [eax+0Ch]` tail call.
// PRIORITY def8 (DEF18, 0x013B8AAC campaign run 2): was row-local CChangingStateComponent / CObserver / CManager / scroll-bar models over
//   the made-up global NUISystem::g_pActiveScrollingViewport; now the shared engine/NUISystem_CScrollingViewport.h (CViewport ->
//   CChangingStateComponent -> CComponent, CObserver at +4) with FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE (Ego_d's
//   protected static ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A, one PDB set, through FableWin.pdb's inline
//   accessors) and engine/NUISystem_CManager.h. The base call is CViewport::ChangeState, which CViewport inherits from
//   CChangingStateComponent (0x0052CF40). Events: UI_EVENT_RIGHT_STICK_UP 6, UI_EVENT_RIGHT_STICK_DOWN 7, UI_EVENT_MOUSE_MOVEMENT 0x19.
#define FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE
#include "engine/NUISystem_CScrollingViewport.h"
#include "engine/NUISystem_CManager.h"
void NUISystem::CScrollingViewport::ChangeState(unsigned long state)
{
    switch (state) {
    case 0:
        CManager::GetInstance()->RemoveObserver(this);
        if (GetPViewportListeningToMouse() == this)
            SetPViewportListeningToMouse(0);
        CViewport::ChangeState(state);
        if (PScrollBar)
            CManager::GetInstance()->RemoveObserver(PScrollBar);
        if (PScrollBarOutside)
            CManager::GetInstance()->RemoveObserver(PScrollBarOutside);
        break;
    case 1:
    case 3:
        CManager::GetInstance()->AddObserver(this);
        ObserveEvent(UI_EVENT_RIGHT_STICK_UP);
        ObserveEvent(UI_EVENT_RIGHT_STICK_DOWN);
        ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        if (GetPViewportListeningToMouse() == 0)
            SetPViewportListeningToMouse(this);
        CViewport::ChangeState(state);
        if (PScrollBar) {
            CManager::GetInstance()->AddObserver(PScrollBar);
            PScrollBar->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        if (PScrollBarOutside) {
            CManager::GetInstance()->AddObserver(PScrollBarOutside);
            PScrollBarOutside->ObserveEvent(UI_EVENT_MOUSE_MOVEMENT);
        }
        break;
    default:
        CViewport::ChangeState(state);
        break;
    }
}
