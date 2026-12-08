// std::list<NUISystem::CEditBox*, allocator<NUISystem::CEditBox*> >::list(const allocator_type&) -- STLport 4.6 list constructor: the
//   base constructor allocates the 12-byte sentinel node and links it to itself
// Leaf: ??0?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCEditBox@NUISystem@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005931DA, 27 bytes, thiscall `ret 4`, /Os (`and dword ptr [esi],0 ; push 0Ch ; call malloc`).
// Identity: the constructor 0x00590D32 builds CTCInventory::EditBoxes (+0x144; Ego_r.pdb list<NUISystem::CEditBox *,std::allocator<
//   NUISystem::CEditBox *> >) through it (0x00590D81, the allocator temporary's address pushed); ported onto engine/CTCInventory.h (agent
//   DEF58 run ca), that row calls this spelling. The same list's ~_List_base is 0x005931F5 and its clear 0x00592BA7 (landed, same family).
// Name: STLport 4.6 `explicit list(const allocator_type& __a = allocator_type())`; std:: names are not carved and the PDBs' list is
//   Dinkumware (FableWin.pdb has only ??0?$list@...@QAE@XZ), so a plain std:: spelling (agree_std, Q57-2: no descriptive line). Was the
//   made-up free function ?DoublyLinkedList_InitHead@@YIPAPAXPAPAXPAX1@Z (catalog DoublyLinkedList_InitHead); 0x00590D32 bound it as the
//   made-up ??0CEditBoxList@@QAE@ABU?$CAllocator@PAX@@@Z.
// Callees: malloc 0x00BFEA0E (allocator<_List_node>::allocate, inlined).
// Model: the shared stlport/fable_containers.h list; _List_base's constructor expanded into list(a) as retail does
//   (FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE, the landed list<CSliderAnimator> 0x005792BF form).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }
template std::list<NUISystem::CEditBox*>::list(const std::allocator<NUISystem::CEditBox*>&);
