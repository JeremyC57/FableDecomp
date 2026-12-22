// std::_Rb_tree_iterator<pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, _Nonconst_traits<..> >::operator--() -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F51F0, 79 bytes; MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x006F5400 (this kit's insert_unique of the same tree) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Decrement@CRetailTreeIterator@@QAEAAU1@XZ.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/EActionRegisteredType.h"

template std::_Rb_tree_iterator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, std::_Nonconst_traits<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >& std::_Rb_tree_iterator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, std::_Nonconst_traits<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >::operator--(void);
