// NUISystem::CSpellContainerList::ProcessEvent(NUISystem::EEvent event) -- the spell-assignment list's input observer: rate-limited by InputDelay; left / back releases the exclusive focus (accepting every container's assignments and firing UI action RESET_ASSIGNED_SPELLS), list up / down scrolls, rotate left / right moves the spell selection marker within the selected container, assign creates a UI_SPELL_TEMPLATE sprite in the selected slot (UNASSIGN_SPELL for the slot it left, then ASSIGN_SPELL, each with the flattened slot index), unassign clears it (UNASSIGN_SPELL)
// Leaf: ?ProcessEvent@CSpellContainerList@NUISystem@@UAEXW4EEvent@2@@Z
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER   // 0x0041C88F: ??_GCActionParam is size code, this unit is speed code
#define FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER   // 0x0041C8C5: ??_GCActionParamULONG is size code
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSPELLCONTAINER_VIRTUALS
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CChangingStateComponent.h"
template<> void std::list<NUISystem::CActionParam*>::push_back(NUISystem::CActionParam* const& x);   // 0x0042B646
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CSpellContainer.h"
#include "engine/NUISystem_CManager.h"
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR   // DEF52: the shared model (was a local CActionParamULONG with an out-of-line dtor); this TU's
                                              //   ??_GCActionParamULONG copy then expands the dtor (the /O2 inline body, no out-of-line call)
#include "engine/NUISystem_CActionParamULONG.h"

#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE
#include "engine/NUISystem_CSpellContainerList.h"
template<> CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction* data);    // 0x0042AA29
template<> CCountedPointer<NUISystem::CAction>::~CCountedPointer();                           // 0x00429B72
template<> CCountedPointer<NUISystem::CComponent>::CCountedPointer(NUISystem::CComponent* data);   // 0x00429C15
template<> CCountedPointer<NUISystem::CComponent>::~CCountedPointer();                        // 0x00429C53

void NUISystem::CSpellContainerList::ProcessEvent(EEvent event)
{
    if (Time - LastInputTime < InputDelay)
        return;
    switch (event) {
    case UI_EVENT_LEFT:
    case UI_EVENT_BACK:
        if (this == CManager::GetInstance()->GetExclusiveObserver()) {
            CManager::GetInstance()->RemoveExclusiveObserver(this);
            CManager::GetInstance()->SetEvent(UI_EVENT_BACK);
            HideSpellSelectionChild();
            LastInputTime = Time;
            for (unsigned long i = 0; i < SpellContainers.size(); ++i)
                ((CSpellContainer*)SpellContainers[i])->AcceptAssignments();
            CCountedPointer<CAction> action(new CAction);
            action->ActionType = UI_ACTION_TYPE_RESET_ASSIGNED_SPELLS;
            CManager::GetInstance()->Action(action);
        }
        break;
    case UI_EVENT_SPELL_LIST_UP:
        ScrollDown();
        LastInputTime = Time;
        break;
    case UI_EVENT_SPELL_LIST_DOWN:
        ScrollUp();
        LastInputTime = Time;
        break;
    case UI_EVENT_SPELL_ROTATE_LEFT: {
        unsigned long previous = SpellIndex;
        if (previous == 0)
            SpellIndex = SpellContainers[SelectedChild]->GetChildren().size() - 1;
        else
            SpellIndex = previous - 1;
        if (SpellSelectionChild) {
            CComponent* container = SpellContainers[SelectedChild];
            CComponent* from = container->GetChildren()[previous].Data;
            CComponent* to = container->GetChildren()[SpellIndex].Data;
            SpellSelectionChild->ChangePositionDelta(to->GetTargetPosition() - from->GetTargetPosition(), 0.2f, false);
        }
        LastInputTime = Time;
        break;
    }
    case UI_EVENT_SPELL_ROTATE_RIGHT: {
        unsigned long previous = SpellIndex;
        if (SpellIndex == SpellContainers[SelectedChild]->GetChildren().size() - 1)
            SpellIndex = 0;
        else
            ++SpellIndex;
        if (SpellSelectionChild) {
            CComponent* container = SpellContainers[SelectedChild];
            CComponent* from = container->GetChildren()[previous].Data;
            CComponent* to = container->GetChildren()[SpellIndex].Data;
            SpellSelectionChild->ChangePositionDelta(to->GetTargetPosition() - from->GetTargetPosition(), 0.2f, false);
        }
        LastInputTime = Time;
        break;
    }
    case UI_EVENT_SPELL_ASSIGN: {
        CSpellContainer* container = (CSpellContainer*)SpellContainers[SelectedChild];
        CCountedPointer<CComponent> spell(CManager::GetInstance()->CreateComponent("UI_SPELL_TEMPLATE", false));
        ((CSprite*)spell.Data)->SetGraphicIndex(SpellToAssign);
        long slot = container->AssignSpell(spell, SpellIndex);
        if (slot != -1) {
            CCountedPointer<CAction> action(new CAction);
            action->ActionType = UI_ACTION_TYPE_UNASSIGN_SPELL;
            action->AddParam(new CActionParamULONG((SpellContainers.size() - SelectedChild - 1) * container->GetBaseSpells().size() + slot));
            CManager::GetInstance()->Action(action);
        }
        CCountedPointer<CAction> action(new CAction);
        action->ActionType = UI_ACTION_TYPE_ASSIGN_SPELL;
        action->AddParam(new CActionParamULONG((SpellContainers.size() - SelectedChild - 1) * container->GetBaseSpells().size() + SpellIndex));
        CManager::GetInstance()->Action(action);
        LastInputTime = Time;
        break;
    }
    case UI_EVENT_SPELL_UNASSIGN: {
        CSpellContainer* container = (CSpellContainer*)SpellContainers[SelectedChild];
        container->UnAssignSpell(SpellIndex);
        CCountedPointer<CAction> action(new CAction);
        action->ActionType = UI_ACTION_TYPE_UNASSIGN_SPELL;
        action->AddParam(new CActionParamULONG((SpellContainers.size() - SelectedChild - 1) * container->GetBaseSpells().size() + SpellIndex));
        CManager::GetInstance()->Action(action);
        LastInputTime = Time;
        break;
    }
    }
}