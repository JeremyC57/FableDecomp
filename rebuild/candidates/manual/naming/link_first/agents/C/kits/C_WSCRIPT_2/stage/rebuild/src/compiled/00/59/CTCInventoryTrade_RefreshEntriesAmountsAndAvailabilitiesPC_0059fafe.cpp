// CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilitiesPC(NUISystem::CComponent* component, std::map<NUISystem::CComponent*, NUISystem::CList*>& lists) -- count a category component's entries for the PC trade screen: for a list component (type 8) with a mapped list, the type-7 entries that are not to be deleted (both counts); otherwise recurse into each type-7 child, adding one plus its counts
// Leaf: ?RefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@PAVCComponent@NUISystem@@AAV?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059FAFE, length 279 bytes, `ret 0Ch` (hidden pair result). Frame-pointer size TU:
// optimize("s",on). FableWin.pdb ?RefreshEntriesAmountsAndAvailabilitiesPC@CTCInventoryTrade@@AAE?AU?$pair@KK@std@@
// PAVCComponent@NUISystem@@AAV?$map@...CList...@std@@@Z.
// Callees: NUISystem::CComponent virtual slots 53 GetChildren (+0xD4), 65 GetType (+0x104) and 63 GetDeletion (+0xFC;
// engine/NUISystem_CComponent.h, engine/NUISystem_CDeletion.h, as the recursion 0x0059E6BD), map<CComponent*, CList*>::find @ 0x005B1A43 (catalog
// "std::set_FindLE" is propagated; STLport node: value +0x14, end() = the header at +0), CTCInventoryTrade::
// RecurseRefreshEntriesAmountsAndAvailabilitiesPC @ 0x0059E6BD (hidden pair result).
// Shape: the counts are one named result pair (its first lives in ebx, its second in the pair's frame home, which is why
// retail keeps a 0x14 frame with an unused word at [ebp-0Ch]) returned by copy through the hidden pointer; the map find is
// the shared stlport/fable_map.h's, whose _M_find is called out of line, and the caller hands it the component
// argument slot itself instead of homing a key copy there;
// the mapped-list loop re-fetches the list's children through the virtual for every access, the recursion loop reads the
// component's vector once (begin loaded before end for the size); `this` is parked in [ebp-4] across the virtual calls.
// Layout: STLport vector<CCountedPointer<CComponent> > (8-byte elements, object word first).
// NF50 (round 7): the local std::pair / CListMap / SListMapNode stand-ins are the shared stlport/fable_map.h
// map<NUISystem::CComponent*, NUISystem::CList*> (FableWin.pdb parameter type), with STLport's _M_find member template called out of line,
// so the call @ 0x005B1A43 binds
// ??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@ABQAVCComponent@NUISystem@@@Z
// (nf44 entry 53). The row's own leaf is now the PDB symbol: the real map parameter (AAV?$map@..., was AAUCListMap@@) and the PDB
// access (AAE private, as engine/CTCInventoryTrade.h and the landed callers bind it; was QAE).
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CList.h"
#pragma optimize("s", on)   // after the includes: their inline functions are compiled in the mode of the place where they stand, for speed as in Fable.exe

class CTCInventoryTrade { private:              // Ego_r.pdb / FableWin.pdb: private members (AAE), as engine/CTCInventoryTrade.h
    std::pair<unsigned long, unsigned long> RecurseRefreshEntriesAmountsAndAvailabilitiesPC(NUISystem::CComponent* component, std::map<NUISystem::CComponent*, NUISystem::CList*>& lists);   // 0x0059E6BD
    std::pair<unsigned long, unsigned long> RefreshEntriesAmountsAndAvailabilitiesPC(NUISystem::CComponent* component, std::map<NUISystem::CComponent*, NUISystem::CList*>& lists);
};

std::pair<unsigned long, unsigned long> CTCInventoryTrade::RefreshEntriesAmountsAndAvailabilitiesPC(NUISystem::CComponent* component, std::map<NUISystem::CComponent*, NUISystem::CList*>& lists)
{
    std::pair<unsigned long, unsigned long> result(0, 0);
    const std::vector<CCountedPointer<NUISystem::CComponent> >& children = component->GetChildren();
    if (component->GetType() == NUISystem::UI_TYPE_LIST) {
        std::map<NUISystem::CComponent*, NUISystem::CList*>::iterator found = lists.find(component);
        if (found != lists.end()) {
            NUISystem::CList* list = found->second;
            for (unsigned long i = 0; i < list->GetChildren().size(); ++i) {
                if (list->GetChildren()[i]->GetType() == NUISystem::UI_TYPE_MENU_ENTRY && list->GetChildren()[i]->GetDeletion().Method == NUISystem::CDeletion::UI_DO_NOT_DELETE) {
                    ++result.first;
                    ++result.second;
                }
            }
        } else {
            for (unsigned long i = 0; i < children.size(); ++i) {
                if (children[i]->GetType() == NUISystem::UI_TYPE_MENU_ENTRY) {
                    std::pair<unsigned long, unsigned long> sub = RecurseRefreshEntriesAmountsAndAvailabilitiesPC(children[i].Data, lists);
                    result.first += sub.first + 1;
                    result.second += sub.second;
                }
            }
        }
    }
    return result;
}
