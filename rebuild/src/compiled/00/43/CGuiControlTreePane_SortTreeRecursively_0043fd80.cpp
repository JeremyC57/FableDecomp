// std::_List_base<NPlayerGui::CAutoPickupBar::CAutoPickup>::~_List_base() -- STLport list teardown: clear() frees every node and
//   re-links the sentinel to itself, then the sentinel is freed
// Leaf: ??1?$_List_base@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043FD80, thiscall, no arguments.
// Identity (NF523, 2026-11-30; RHP27-1, NF518 guard): every retail caller is in CAutoPickupBar::Pickups context (+0x68,
//   std::list<CAutoPickup>, Ego_r.pdb): CCountedPointer<NPlayerGui::CAutoPickupBar>::DeleteData 0x00444E50 (`lea ecx,[esi+68h] ; call`;
//   Reset<CAutoPickupBar> 0x004452E0 stores it), the stat-bar destructor 0x00443220 and deleting destructor 0x00443CA0 (fourth in FableWin's
//   stat-bar order), and the ~list thunk 0x00440720 (`jmp`). The element is spelled VCAutoPickup@CAutoPickupBar@NPlayerGui@@ in Ego_r and
//   FableWin. Byte-identical to 0x0043FCF0 / 0x0043FD40, unfolded. Descriptive-by-library (STLport), as 0x0043FCF0. Was the made-up local
//   List::Destroy model (?Destroy@List@@QAEXXZ, shared with 0x0043FD40).
// Callees: free 0x00BFEA14 (the node allocator's deallocate).
// Shape: stlport/fable_containers.h's default ~_List_base emitted through an explicit instantiation. CAutoPickup is the nested class of
//   engine/NPlayerGui_CAutoPickupBar.h, a NEW header proposed to the header lane with this row (NF523 HEADERS/): this row lands only
//   with that header.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"

template std::_List_base<NPlayerGui::CAutoPickupBar::CAutoPickup, std::allocator<NPlayerGui::CAutoPickupBar::CAutoPickup> >::~_List_base();
