// NUISystem::CDraggable::OnUnhovered() -- turns the mouse cursor back to the pointer unless another draggable is still hovered
// Leaf: ?OnUnhovered@CDraggable@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A740, 125 bytes (+ int3 padding), virtual thiscall; tail `jmp [eax+25Ch]` (the cursor's TurnToPointer).
// Identity: slot 144 of CDraggable's vtable 0x0124BA94 (CHoverable slot 144 OnUnhovered; 143 OnHovered 0x0055A5B0 and 146 OnLeftClicked
// 0x0055A5D0 are the landed neighbours); Ego_r.pdb + FableWin.pdb ?OnUnhovered@CDraggable@NUISystem@@MAEXXZ.
// Callees: NUISystem::CClickable::OnUnhovered 0x0055AEF0 (qualified base call; landed under the placeholder ?OnUnhovered@CClickable_Retail@@QAEXXZ,
// NAME_FIXES.tsv; bound here by TABLE_CHANGES), CManager::GetInstance 0x0041E5F2; virtual: GetType (slot 65, +0x104) of each hovered item,
// CMouseCursor::TurnToPointer (slot 151, +0x25C; 0x0055C5B0). Data: CHoverable::GAlreadyHovered 0x013B8AD4 (the STLport list's node word).
// Shape: PMouseCursor is a CComponent* (CManager::GetMouseCursor, inline); the cast to CMouseCursor is Ego_d's GFDebugPDynamicCast in release
// form. UI_TYPE_DRAGGABLE 35 / UI_TYPE_SCROLLBAR 41 are the two draggable types; the item itself is skipped (`cmp esi,ebp`).
// Headers: shared NUISystem_CScrollBar.h (CDraggable), NUISystem_CManager.h (FABLE_RETAIL_CMANAGER_GETMOUSECURSOR), NUISystem_CMouseCursor.h
// (new opt-in FABLE_RETAIL_CMOUSECURSOR_TURNTO, slots 149-151).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_TURNTO
#include "engine/NUISystem_CScrollBar.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CMouseCursor.h"
namespace NUISystem {
void CDraggable::OnUnhovered()
{
    CClickable::OnUnhovered();
    CMouseCursor* pmouse_cursor = (CMouseCursor*)CManager::GetInstance()->GetMouseCursor();
    if (pmouse_cursor) {
        bool other_draggable_hovered = false;
        for (std::list<CHoverable*>::iterator it = GAlreadyHovered.begin(); it != GAlreadyHovered.end(); ++it) {
            CHoverable* hovered = *it;
            if ((hovered->GetType() == UI_TYPE_DRAGGABLE || hovered->GetType() == UI_TYPE_SCROLLBAR) && hovered != this)
                other_draggable_hovered = true;
        }
        if (!other_draggable_hovered)
            pmouse_cursor->TurnToPointer();
    }
}
}
