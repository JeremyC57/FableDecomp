// std::list<NUISystem::CEditBox*>::~list() -- STLport 4.6 list destructor (`~list() { }`): a tail jump to the base _List_base's destructor
//   (0x005931F5, kept out of line in this size TU)
// Leaf: ??1?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593A08, 5 bytes: `jmp 0x005931F5`. No reference in retail (the TU's pick-any copy the linker kept);
//   new row (it had no manifest line: MANIFEST_ROW.tsv).
// Identity (agent DEF57, 2026-12-08): CTCInventory::EditBoxes (Ego_r.pdb +0x144, list<NUISystem::CEditBox*>) destroyed on the shared
//   stlport/fable_containers.h: the ported 0x00589C55 ~CTCInventory (run tc) emits this exact COMDAT (`jmp ~_List_base`, the target its
//   own row 0x005931F5, run tc). The same shape as ~list<NUISystem::CComponent*> 0x0042B6D2 = `jmp 0x0042ABCA` (fable_containers.h).
// Name: FableWin.pdb carries this exact spelling (0x0214C677; one PDB set, used as proven: list<T, allocator<T> > mangles alike in
//   Dinkumware and STLport; its base ~_List_base has no PDB name).
// Model: the landed 0x004DF54F form: explicit instantiation of the shared header's destructor, with the base destructor declared only
//   (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE, the list<long> opt-in), so ~list is the 5-byte tail jump.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "stlport/fable_containers.h"
namespace NUISystem { class CEditBox; }

template std::list<NUISystem::CEditBox*, std::allocator<NUISystem::CEditBox*> >::~list();