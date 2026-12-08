// std::_List_base<NUISystem::CEditBox*, allocator<NUISystem::CEditBox*> >::~_List_base() -- STLport 4.6 list base destructor: clear() releases every node, then the sentinel node is freed
// Leaf: ??1?$_List_base@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005931F5, 23 bytes, thiscall plain `ret`, /Os (`pop ecx` after free).
// Identity: the landed CTCInventory::~CTCInventory 0x00589C55 destroys CTCInventory::EditBoxes (+0x144; Ego_r.pdb
//   list<NUISystem::CEditBox *,std::allocator<NUISystem::CEditBox *> >) through it (0x00589D19); ported onto engine/CTCInventory.h (DEF57
//   run tc), that row's object calls this spelling there and emits it as a COMDAT with these bytes, and emits the implicit `~list() { }`
//   as `jmp ~_List_base`: retail's unreferenced 0x00593A08 `jmp 0x005931F5` (the list<CComponent*> pair 0x0042B6D2 / 0x0042ABCA,
//   stlport/fable_containers.h). Its callee 0x00592BA7 is the same list's clear, bound by the landed 0x00587847 as
//   ?clear@?$_List_base@PAVCEditBox@NUISystem@@...@std@@QAEXXZ.
// Name: STLport 4.6.2 `_List_base::~_List_base` (`_list.h`: `~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }`), in no
//   PDB name set (std:: names are not carved; the PDBs' ??1?$list is Dinkumware): descriptive_names line. Was the made-up placeholder
//   ??1list_T_005931f5@std@@QAE@XZ (catalog std::list<T_005931f5>::~list); 0x00589C55 bound it as the made-up ??1CEditBoxList@@QAE@XZ.
// Callees: clear 0x00592BA7 (declared only: FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE, so the TU calls the landed COMDAT), free 0x00BFEA14
//   (allocator<_List_node>::deallocate).
// Model: the shared stlport/fable_containers.h list and its STLport destructor; the TU is /Os as retail.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
template std::_List_base<NUISystem::CEditBox*, std::allocator<NUISystem::CEditBox*> >::~_List_base();
