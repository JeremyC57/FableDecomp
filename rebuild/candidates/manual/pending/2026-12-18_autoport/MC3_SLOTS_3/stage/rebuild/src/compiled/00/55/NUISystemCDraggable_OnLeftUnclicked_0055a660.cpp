// NUISystem::CDraggable::OnLeftUnclicked() -- drops a dragged draggable (the dropped / dropped-nowhere actions), resets the mouse cursor, then the clickable's release
// Leaf: ?OnLeftUnclicked@CDraggable@NUISystem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A660, 224 bytes (+ padding), virtual thiscall; both paths tail-jump CClickable::OnLeftUnclicked.
// Identity: slot 147 of CDraggable's vtable 0x0124BA94 (CClickable slot 147 OnLeftUnclicked; 146 OnLeftClicked 0x0055A5D0 landed);
// Ego_r.pdb + FableWin.pdb ?OnLeftUnclicked@CDraggable@NUISystem@@UAEXXZ.
// Callees: CManager::GetInstance 0x0041E5F2 (four times), NUISystem::CClickable::OnLeftUnclicked 0x0055ACF0 (qualified base call, tail);
// virtual: ExecuteActions (slot 131, +0x20C) on PActionsOnDropped +0x1A0 / PActionsOnDroppedNowhere +0x1A4, CObservable::SetEvent (slot 0 of
// the manager, UI_EVENT_COMPONENT_DROPPED 30), GetType (slot 65) of each hovered item, CMouseCursor TurnToHand / TurnToPointer (149 / 151).
// Shape: CManager::DropComponent / GetDroppedComponent (FableWin.pdb only: one PDB) are inline (PDropped +0xBC stored and read in place):
// PDropped still set after the dropped event runs the dropped-nowhere actions (the bytes; which handler clears it is not traced here).
// Headers: as 0x0055A740 plus the new NUISystem_CManager.h opt-in FABLE_RETAIL_CMANAGER_DROPCOMPONENT.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CMANAGER_DROPCOMPONENT
#define FABLE_RETAIL_CMOUSECURSOR_TURNTO
#include "engine/NUISystem_CScrollBar.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CMouseCursor.h"
namespace NUISystem {
void CDraggable::OnLeftUnclicked()
{
    if (WasDragged) {
        CManager::GetInstance()->DropComponent(this);
        ExecuteActions(PActionsOnDropped);
        CManager::GetInstance()->SetEvent(UI_EVENT_COMPONENT_DROPPED);
        if (CManager::GetInstance()->GetDroppedComponent())
            ExecuteActions(PActionsOnDroppedNowhere);
    }
    CMouseCursor* pmouse_cursor = (CMouseCursor*)CManager::GetInstance()->GetMouseCursor();
    if (pmouse_cursor) {
        bool draggable_hovered = false;
        for (std::list<CHoverable*>::iterator it = GAlreadyHovered.begin(); it != GAlreadyHovered.end(); ++it) {
            CHoverable* hovered = *it;
            if (hovered->GetType() == UI_TYPE_DRAGGABLE || hovered->GetType() == UI_TYPE_SCROLLBAR)
                draggable_hovered = true;
        }
        if (!draggable_hovered)
            pmouse_cursor->TurnToPointer();
        else
            pmouse_cursor->TurnToHand();
    }
    CClickable::OnLeftUnclicked();
}
}
