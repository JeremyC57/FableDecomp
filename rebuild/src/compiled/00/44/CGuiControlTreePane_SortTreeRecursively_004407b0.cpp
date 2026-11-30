// std::_List_base<NPlayerGui::CStatBar::CChangeText>::clear() -- STLport list clear: destroy each node's CChangeText (its CWideString
//   Text, node +0x18 = value +0x10, out of line) and free the node, then re-link the sentinel to itself
// Leaf: ?clear@?$_List_base@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004407B0, thiscall, no arguments.
// Identity (NF523, 2026-11-30; RHP27-1): every retail caller with an element context is NPlayerGui::CStatBar::ChangeTexts
//   (+0x64, std::list<CChangeText>, Ego_r.pdb / FableWin.pdb): the stat-bar destructors 0x00443190 / 0x004431C0 / 0x004431F0 / 0x00443220,
//   the deleting destructors 0x00443BD0 / 0x00443C10 / 0x00443C50 / 0x00443CA0 and CCountedPointer<CStatBar / CCrimeStatBar /
//   CMultiStatBar / CAutoPickupBar>::DeleteData 0x00444D90 / 0x00444DD0 / 0x00444E10 / 0x00444E50 (12 of 14 call sites); the other two
//   are the unreferenced 25-byte list destructors 0x00440EE0 / 0x00442310 (no element context). Folded-address test: none of the
//   address's six binding spellings is in Ego_r, FableWin or Ego_d, so it is not an identical-COMDAT fold. Descriptive-by-library
//   (STLport; the PDBs are Dinkumware builds: ?clear@?$list@VCChangeText@CStatBar@NPlayerGui@@...), as 0x0043FCF0. `clear` is public in
//   STLport's _List_base (the shared stlport/fable_containers.h). Was the made-up free CGuiControlTreePane_SortTreeRecursively model.
// Callees: ??1CWideString@@QAE@XZ 0x0099B510, free 0x00BFEA14 (the node allocator's deallocate).
// Shape: stlport/fable_containers.h's default _List_base::clear() emitted through an explicit instantiation (CChangeText is
//   engine/NPlayerGui_CStatBar.h's `_CHANGE_TEXT_PASS23` nested class).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#include "fable_string.h"
#include "engine/NPlayerGui_CStatBar.h"

template void std::_List_base<NPlayerGui::CStatBar::CChangeText, std::allocator<NPlayerGui::CStatBar::CChangeText> >::clear();
