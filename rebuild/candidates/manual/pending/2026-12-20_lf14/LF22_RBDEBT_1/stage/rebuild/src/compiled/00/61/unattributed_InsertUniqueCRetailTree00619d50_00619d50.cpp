// std::_Rb_tree<long, pair<long const, CRegion> >::insert_unique(value_type const&) -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ?insert_unique@?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBJVCRegion@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBJVCRegion@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00619D50, 211 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x0060C900 (CTCInventoryMap::ConstructMapList); 0x0060EEB0 (CTCInventoryMap::ConstructPCMapList) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?InsertUnique_CRetailTree_00619d50@CRetailTree_00619d50@@QAE?AUSPairIB@@ABUSValue@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CRegion.h"

template std::pair<std::_Rb_tree_iterator<std::pair<long const, CRegion>, std::_Nonconst_traits<std::pair<long const, CRegion> > >, bool> std::_Rb_tree<long, std::pair<long const, CRegion>, std::_Select1st<std::pair<long const, CRegion> >, std::less<long>, std::allocator<std::pair<long const, CRegion> > >::insert_unique(std::pair<long const, CRegion> const&);
