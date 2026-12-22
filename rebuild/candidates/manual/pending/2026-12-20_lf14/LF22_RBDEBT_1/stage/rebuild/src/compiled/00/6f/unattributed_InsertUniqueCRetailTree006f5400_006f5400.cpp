// std::_Rb_tree<EActionRegisteredType, pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > >::insert_unique(value_type const&) -- STLport 4.6 (stlport/fable_map.h), explicit instantiation
// Leaf: ?insert_unique@?$_Rb_tree@W4EActionRegisteredType@@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Select1st@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@U?$less@W4EActionRegisteredType@@@3@V?$allocator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5400, 293 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_RBDEBT_1; best evidence, one source): the retail caller(s) 0x006F5C10 (CCreatureActionBase::StatRegisterClass) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?InsertUnique_CRetailTree_006f5400@CRetailTree_006f5400@@QAE?AUSPairIB@@ABUSValue@@@Z.
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Pick-any: ?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x00514B50's copy (EXTRA_RULES 2026-11-24 pick-any debt)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/EActionRegisteredType.h"

template std::pair<std::_Rb_tree_iterator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, std::_Nonconst_traits<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >, bool> std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> >, std::_Select1st<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > >, std::less<EActionRegisteredType>, std::allocator<std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > > >::insert_unique(std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionBase> > const&);
