// Leaf: ?UpdateHovering@CHoverable@NUISystem@@MAEXXZ
// NUISystem::CHoverable::UpdateHovering() -- per-frame hover tracking: read the mouse box from the front end, and when this component becomes hovered (and no other component claims the mouse) unhover every lower-priority hovered component, mark this one hovered and append it to the global hover list; unhover it when the mouse leaves
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055BF10, 594 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CMANAGER_GETRESTORING
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CChangingStateComponent.h"

namespace NUISystem {
// engine/NUISystem_CClickable.h declares the class without GIsAnyAlreadyHovered 0x0055BB40; the rest is as there.
class CHoverable : public CChangingStateComponent {
public:
    virtual ~CHoverable();
    virtual void RemoveFromHoveredList();              // slot 133 (+0x214)
protected:
    virtual bool IsHovered(C2DBoxI& mouse) const;      // slot 142 (+0x238)
    virtual void OnHovered();                          // slot 143 (+0x23C)
    virtual void OnUnhovered();                        // slot 144 (+0x240)
    virtual void UpdateHovering();                     // slot 145 (+0x244)
    static bool __fastcall GIsAnyAlreadyHovered(C2DBoxI& mouse, CComponent* component);   // 0x0055BB40
    long StateBeforeHovered;                           // +0x15C
    bool WasHovered;                                   // +0x160
    static std::list<CHoverable*> GAlreadyHovered;     // 0x013B8AD4
};

void CHoverable::UpdateHovering()
{
    if (CManager::GetInstance()->GetRestoring())
        return;
    if (!IsObservingEvent(UI_EVENT_MOUSE_MOVEMENT))
        return;
    C2DBoxI mouse;
    if (CManager::GetInstance()->GetMouseCursor()) {
        mouse.TLX = (long)CManager::GetInstance()->GetMouseCursor()->GetPosition().X;
        mouse.TLY = (long)CManager::GetInstance()->GetMouseCursor()->GetPosition().Y;
        CComponent* pointer = CManager::GetInstance()->GetMouseCursor();
        mouse.BRX = (long)(pointer->GetPosition().X + CManager::GetInstance()->GetMouseCursor()->GetSize().X);
        pointer = CManager::GetInstance()->GetMouseCursor();
        mouse.BRY = (long)(pointer->GetPosition().Y + CManager::GetInstance()->GetMouseCursor()->GetSize().Y);
    }
    if (!WasHovered) {
        if (IsHovered(mouse) && !GIsAnyAlreadyHovered(mouse, this)) {
            std::list<CHoverable*> hovered(GAlreadyHovered);
            for (std::list<CHoverable*>::iterator it = hovered.begin(); it != hovered.end(); ++it) {
                CHoverable* other = *it;
                if (IsClickable() && other->IsClickable() && other->IsHovered(mouse)
                    && GetRenderLayer() < other->GetRenderLayer()) {
                    other->OnUnhovered();
                    other->WasHovered = false;
                    other->RemoveFromHoveredList();
                }
            }
            OnHovered();
            WasHovered = true;
            RemoveFromHoveredList();
            GAlreadyHovered.push_back(this);
            return;
        }
    }
    if (WasHovered && !IsHovered(mouse)) {
        OnUnhovered();
        WasHovered = false;
        RemoveFromHoveredList();
    }
}
}
