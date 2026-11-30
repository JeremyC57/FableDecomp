// std::_List_base<NPlayerGui::CMultiStatBar::CStatUpdate>::~_List_base() -- STLport list teardown: clear() frees every node and
//   re-links the sentinel to itself, then the sentinel is freed
// Leaf: ??1?$_List_base@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043FD40, thiscall, no arguments.
// Identity (NF523, 2026-11-30; RHP27-1, NF518 guard): every retail caller is in CMultiStatBar::Updates context (+0x68,
//   std::list<CStatUpdate>, Ego_r.pdb / FableWin.pdb): CCountedPointer<NPlayerGui::CMultiStatBar>::DeleteData 0x00444E10 (`lea ecx,[esi+68h]
//   ; call`; Reset<CMultiStatBar> 0x00445270 stores it), the stat-bar destructor 0x004431F0 and deleting destructor 0x00443C50 (third in
//   FableWin's CStatBar / CCrimeStatBar / CMultiStatBar / CAutoPickupBar order), and the ~list thunk 0x00440710 (`jmp`). The element is
//   spelled VCStatUpdate@CMultiStatBar@NPlayerGui@@ in both PDBs. Byte-identical to 0x0043FCF0 (SDamageValue) and 0x0043FD80 (CAutoPickup),
//   all three unfolded, so each address is one element type. Descriptive-by-library (STLport), as 0x0043FCF0. Was the made-up local
//   List::Destroy model (?Destroy@List@@QAEXXZ, shared with 0x0043FD80).
// Callees: free 0x00BFEA14 (the node allocator's deallocate).
// Shape: stlport/fable_containers.h's default ~_List_base { clear(); deallocate(node, 1); } emitted through an explicit instantiation
//   (CStatUpdate is engine/NPlayerGui_CMultiStatBar.h's `_PASS23` nested class).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CMultiStatBar.h"

template std::_List_base<NPlayerGui::CMultiStatBar::CStatUpdate, std::allocator<NPlayerGui::CMultiStatBar::CStatUpdate> >::~_List_base();
