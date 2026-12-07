// std::_List_base<std::pair<long,long>, std::allocator<std::pair<long,long> > >::clear() -- STLport list clear: free every node after the
//   sentinel (pair<long,long> has a trivial destructor), then link the sentinel to itself
// Leaf: ?clear@?$_List_base@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053C8A9, 39 bytes, size-optimised TU; free 0x00BFEA14.
// Name: the STLport 4.6 _list.c spelling; its only caller is ~_List_base<pair<long,long> > 0x0053C965 (respelt in this run; the same
//   unit, as the landed clear / ~_List_base pair 0x0042A141 / 0x0042AB1C, NF239). STL instances have no PDB names (plain STLport
//   spelling). Was the stand-in ?Clear@List@@QAEXXZ (catalog _global::StdList_Clear_0053c8a9; file CGuiControlTreePane_SortTreeRecursively).
// Model: stlport/fable_containers.h (FABLE_RETAIL_STLP_LIST); the explicit instantiation emits the member as its own COMDAT.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
template void std::_List_base<std::pair<long, long>, std::allocator<std::pair<long, long> > >::clear();
