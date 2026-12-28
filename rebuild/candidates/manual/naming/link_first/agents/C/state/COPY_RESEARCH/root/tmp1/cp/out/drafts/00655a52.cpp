// std::list<NPlayerGui::CStatBar::CChangeText>::erase(iterator position) -- unlink one node, destroy its change text, free the node, return the next position
// Leaf: ?erase@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAE?AU?$_List_iterator@VCChangeText@CStatBar@NPlayerGui@@U?$_Nonconst_traits@VCChangeText@CStatBar@NPlayerGui@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655A52, 44 bytes, thiscall `ret 8` (hidden iterator result + the iterator by
// value; `this` is never read). Only caller: NPlayerGui::CStatBar::UpdateChangeTexts @ 0x00646C30 (the
// `it = ChangeTexts.erase(it)` of a finished change text; Ego_r.pdb: CStatBar::ChangeTexts is a
// list<CStatBar::CChangeText> at +0x6C).
// Callees: CChangeText's `scalar deleting destructor' @ 0x0043F750 (given 0: the value's IMPLICIT destructor, which runs
// ~CWideString on Text +0x10; speed code: the class definition stands above the size pragma), free @ 0x00BFEA14 (the node allocator).
// Label correction: the catalog "CLandscapeBackground_RemoveNode" is propagated; this is STLport list::erase.
// Shape: STLport 4.x verbatim: next/prev read from the node, `prev->_M_next = next ; next->_M_prev = prev`,
// `_Destroy(&n->_M_data)`, `_M_node.deallocate(n, 1)`, `return iterator(next)` (an iterator with user constructors is
// returned through the hidden pointer). An explicit destructor call on a class whose destructor is implicit and
// non-trivial goes through its `??_G` with 0 (GOTCHAS, 0x579D18).
// Layout: node next +0, prev +4, CChangeText +8 (0x24 bytes: OldOffset, Offset, Text +0x10, Value, Colour,
// StartToEnd, PercentageThrough).
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_STLP_LIST
#include "engine/NPlayerGui_CStatBar.h"

namespace {
// Fidelity: scaffolding, not retail: the implicit destructor is first used here, in speed mode, so that its deleting destructor 0x0043F750 is
// speed code as in Fable.exe (VC7.1 gives ??_G of an implicit destructor the mode at the first use). Internal to this TU; never called.
struct ChangeTextUser : NPlayerGui::CStatBar { static void Destroy(CChangeText* p){p->~CChangeText();} };
}
#pragma optimize("s", on)
template std::list<NPlayerGui::CStatBar::CChangeText>::iterator std::list<NPlayerGui::CStatBar::CChangeText>::erase(iterator);
