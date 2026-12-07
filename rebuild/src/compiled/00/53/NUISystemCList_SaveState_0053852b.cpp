// NUISystem::CList::SaveState() -- snapshot the previously selected lists (CList::GPreviousSelected, walked back to front) as
//   {GetSelectedChild(), GetCurrentStateIndex()} pairs in a CListState, returned by value
// Leaf: ?SaveState@CList@NUISystem@@UAE?AUCListState@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053852B, 131 bytes, `ret 4`; size-optimised body (`optimize("s", on)`: /Os picks the ebp frame
//   itself). The pragma follows the includes (R29-2, DEF30): the header's non-template inline members (_List_iterator_base::_M_incr /
//   _M_decr / operator!=, emitted as pick-any COMDATs) then compile at the file's /O2 and equal retail's kept copies 0x0041C7A0 /
//   0x0041C7B0 / 0x0041C7C0 (edx form); with the pragma first they compile /Os and _M_decr reads NEQ (eax form) at 0x0041C7B0.
//   The leaf and the template members it instantiates (insert 0x0053CA7B, the list<pair<long,long> > members) are the same either way.
//   Slot 159 of ??_7CList@NUISystem@@6BCUIInterface@1@@.
// Callees: STLport list<pair<long,long> > (engine/NUISystem_CListState.h over stlport/fable_containers.h): _List_base ctor 0x0053C94A,
//   insert 0x0053CA7B (push_back), the copy ctor 0x0053CB20 (the return copies the named local), ~_List_base 0x0053C965; each list's
//   slots 142 GetSelectedChild (+0x238) and 86 GetCurrentStateIndex (+0x158); CList::GPreviousSelected 0x013B8A98 through the public
//   GetPreviousSelected() (FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT), its begin re-read each pass.
// Names: Ego_r + FableWin name sets. Was the same self over a row-local CComponent / CList / std::list model with a made-up global
//   ?g_ListRegistry@@3V?$list@..U?$allocator..@A and struct-allocator list spellings; now a port onto the shared headers. The walk is a
//   std::reverse_iterator over the list iterator (existing opt-ins FABLE_RETAIL_ICON_REVERSE_ITERATOR_PASS29 + FABLE_RETAIL_STLP_FIND_IF_INPUT
//   for the list iterator's traits); a forward loop with a copied iterator swaps esi / edi (landing def29_su held_ss).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_ICON_REVERSE_ITERATOR_PASS29
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CListState.h"
#pragma optimize("s", on)
namespace NUISystem {
CListState CList::SaveState()
{
    CListState state;
    typedef std::reverse_iterator<std::list<CList*>::iterator> reverse_iterator;
    for (reverse_iterator it(GetPreviousSelected().end()); it != reverse_iterator(GetPreviousSelected().begin()); ++it) {
        CList* list = *it;
        long selected = list->GetSelectedChild();
        long stateIndex = list->GetCurrentStateIndex();
        state.Structure.push_back(std::pair<long, long>(selected, stateIndex));
    }
    return state;
}
}
