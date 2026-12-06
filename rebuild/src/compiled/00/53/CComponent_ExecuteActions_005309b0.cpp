// NUISystem::CComponent::ExecuteActions(std::list<CCountedPointer<CAction> >*) -- hand every action of the list to the UI manager
// Leaf: ?ExecuteActions@CComponent@NUISystem@@UAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z
// Retail 0x005309B0, 43 bytes. CComponent vftable slot 131 (Ego_r + FableWin). Callees: CManager::GetInstance 0x0041E5F2 (__fastcall), the
// manager's Action (slot 14, +0x38) with each list element. Null list: nothing.
// PRIORITY def20 (DEF19): was `CComponent_Retail::ExecuteActions(CActionList*)` over row-local list / manager models (the manager slot
// spelled ExecuteAction); now the shared engine/NUISystem_CComponent.h and engine/NUISystem_CManager.h (Action, Ego_r + FableWin).
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CManager.h"
void NUISystem::CComponent::ExecuteActions(std::list<CCountedPointer<NUISystem::CAction> >* actions)
{
    if (actions) {
        for (std::list<CCountedPointer<NUISystem::CAction> >::iterator it = actions->begin(); it != actions->end(); ++it)
            NUISystem::CManager::GetInstance()->Action(*it);
    }
}
