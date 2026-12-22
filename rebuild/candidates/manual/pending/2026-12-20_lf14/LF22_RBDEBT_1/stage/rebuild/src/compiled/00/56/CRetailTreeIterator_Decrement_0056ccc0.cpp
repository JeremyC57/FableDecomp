// std::_Rb_tree_iterator<pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, _Nonconst_traits<..> >::operator--() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056CCC0, 79 bytes; MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x0056D9F0 (this kit's insert_unique of the same tree) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Decrement@CRetailTreeIterator@@QAEAAU1@XZ.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
namespace NUISystem { class CMenuEntry; class CComponent; }

template std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*> > >& std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*> > >::operator--(void);
