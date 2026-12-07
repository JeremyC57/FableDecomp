// std::_List_base<std::pair<EDamageAttribute,long>, std::allocator<std::pair<EDamageAttribute,long> > >::~_List_base() -- STLport list base
//   destructor of CTCHeroExperience::AttackHistory: free every node (clear expanded), re-link the sentinel to itself, free the sentinel
// Leaf: ??1?$_List_base@U?$pair@W4EDamageAttribute@@J@std@@V?$allocator@U?$pair@W4EDamageAttribute@@J@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DA9A0, speed TU (the loop head aligned by `lea esp,[esp+0]`, `add esp,4` after each free).
// Identity: its only caller is the implicit ~CTCHeroExperience 0x006DB7E0 (`lea ecx,[esi+50h] ; call 6DA9A0h`), +0x50 = Ego_r.pdb
//   CTCHeroExperience::AttackHistory, list<std::pair<EDamageAttribute,long> > (ghidra_out/struct_layouts_egor.tsv; retail STLport list 4
//   bytes). STLport 4.6's ~list is empty and inline; the clear + deallocate body is ~_List_base's (_list.h), as the landed ~_List_base
//   rows 0x0042AB73 / 0x0053C965 (the latter the /Os pair<long,long> copy, clear out of line). STL instances have no PDB names (plain
//   STLport spelling). Was a row-local fastcall model with a propagated label (CGuiControlTreePane::SortTreeRecursively, catalog
//   StdList_Clear_006da9a0); ~CTCHeroExperience bound it as the made-up ??1CAttackHistoryList@@QAE@XZ.
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST); the explicit instantiation emits the destructor as its own COMDAT, clear
//   expanded at /O2 as retail. engine/EDamageAttribute.h (both raw PDBs' enumerators).
#define FABLE_RETAIL_STLP_LIST
#include "engine/EDamageAttribute.h"
#include "stlport/fable_containers.h"
template std::_List_base<std::pair<EDamageAttribute, long>, std::allocator<std::pair<EDamageAttribute, long> > >::~_List_base();
