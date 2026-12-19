// NUISystem::CDraggable::UpdateMouseCursor() -- while the mouse moves, shows the closed hand over a dragged draggable, the open hand over any other, else the pointer
// Leaf: ?UpdateMouseCursor@CDraggable@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A7C0, 201 bytes (+ padding), virtual thiscall; three tails `jmp [reg+254h/258h/25Ch]`.
// Identity: slot 153 of CDraggable's vtable 0x0124BA94 and of CScrollBar 0x0124B7E4 (the class's last new virtual after IsDragged 150
// 0x0055A330, SetPositionBeforeDrag 151 0x0055A340, SetSnapBackIfDroppedNowhere 152 0x0055A360; engine/NUISystem_CScrollBar.h slot map);
// Ego_r.pdb + FableWin.pdb ?UpdateMouseCursor@CDraggable@NUISystem@@MAEXXZ. Called by ChangePosition 0x0055A630 (landed, +0x264 call).
// Callees: CObserver::IsObservingEvent (slot 2 of the +4 sub-object, event UI_EVENT_MOUSE_MOVEMENT 25), CManager::GetInstance 0x0041E5F2;
// virtual: GetType (slot 65) and CDraggable::IsDragged (slot 150, +0x258) of each hovered draggable, CMouseCursor TurnToHand / TurnToClosedHand /
// TurnToPointer (slots 149 / 150 / 151). Data: CHoverable::GAlreadyHovered 0x013B8AD4; WasDragged +0x19C seeds the dragged flag.
// Headers: as 0x0055A740 (FABLE_RETAIL_CMOUSECURSOR_TURNTO, FABLE_RETAIL_CMANAGER_GETMOUSECURSOR).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_TURNTO
#include "engine/NUISystem_CScrollBar.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CMouseCursor.h"
namespace NUISystem {
void CDraggable::UpdateMouseCursor()
{
    if (IsObservingEvent(UI_EVENT_MOUSE_MOVEMENT)) {
        CMouseCursor* pmouse_cursor = (CMouseCursor*)CManager::GetInstance()->GetMouseCursor();
        if (pmouse_cursor) {
            bool draggable_hovered = false;
            bool dragged = WasDragged;
            for (std::list<CHoverable*>::iterator it = GAlreadyHovered.begin(); it != GAlreadyHovered.end(); ++it) {
                CHoverable* hovered = *it;
                if (hovered->GetType() == UI_TYPE_DRAGGABLE || hovered->GetType() == UI_TYPE_SCROLLBAR) {
                    draggable_hovered = true;
                    if (dragged || ((CDraggable*)hovered)->IsDragged())
                        dragged = true;
                }
            }
            if (!draggable_hovered)
                pmouse_cursor->TurnToPointer();
            else if (dragged)
                pmouse_cursor->TurnToClosedHand();
            else
                pmouse_cursor->TurnToHand();
        }
    }
}
}
