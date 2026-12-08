// std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::find<unsigned long>(unsigned long const &) const -- STLport 4.6.1 const find(const _KT&): _M_find inlined
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EB20, 71 bytes.
// Types (proven, agentFAM11, 2026-11-12): set<long>, the const member-template find (STLport 4.6.1 _tree.h under _STLP_MEMBER_TEMPLATES). Sources: (1) retail: the
//   landed real-typed CEngineSurfaceCompositionManager::UpdateDiskCache 0x00B2D9F0 calls this const instance out of line (push &key ; push &result ;
//   call, hidden const_iterator result) and its relocation binds exactly this spelling (rebuild/oracles/reloc_bindings.tsv; fable_map.h
//   FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE documents the call); (2) Ego_r.pdb / FableWin.pdb carry set<long> (_Tset_traits<long>).
//   Was the placeholder std::_Rb_tree<CUnprovenKey_00b2eb20,CUnprovenValue_00b2eb20,CUnprovenKeyOfValue_00b2eb20,std::less<CUnprovenKey_00b2eb20>,std::allocator<CUnprovenValue_00b2eb20> >::find (leaf ?find@?$_Rb_tree@UCUnprovenKey_00b2eb20@@UCUnprovenValue_00b2eb20@@UCUnprovenKeyOfValue_00b2eb20@@U?$less@UCUnprovenKey_00b2eb20@@@std@@V?$allocator@UCUnprovenValue_00b2eb20@@@5@@std@@QAE?AU?$_Rb_tree_iterator@UCUnprovenValue_00b2eb20@@U?$_Nonconst_traits@UCUnprovenValue_00b2eb20@@@std@@@2@ABUCUnprovenKey_00b2eb20@@@Z); name-only change: the
//   retail body, now spelled as the const member template the caller binds (the placeholder was the non-const find).
// Model: the shared stlport/fable_map.h tree with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY (the STLport 4.6.1 const member-template
//   find, _M_find inlined); explicit instantiation emits the member as its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was CRetailTree_longkey::find).
// Key type (NFB1, 2026-12-08): _KT = unsigned long, not long. Sources: (1) FableWin.pdb S_BPREL32 of UpdateDiskCache's key local
//   graphic_index is `unsigned long` (DEF59 q_b0082afa0); (2) the genuine STLport 4.6.1 _set.h 171-173 forwards _KT
//   (`template <class _KT> iterator find(const _KT& __x) const { return _M_t.find(__x); }`), so the caller's unsigned key instantiates
//   the tree's find<unsigned long>; the real-typed 0x00B2D9F0 then reproduces retail (RELOCATION_MATCH, its call relocation binds this
//   spelling). The other byte-identical copy 0x00616580 is find<long> (its callers pass long). VC7.1 emits the same 71 bytes for both.
//   (3) exclusion: retail keeps two physical copies (no ICF) and the libraries share STLport spellings, so the copies need two names;
//   0x00616580 is find<long>. The byte match of 0x00B2D9F0 is consistent, not discriminating (its landed `const long` key matched too):
//   the name rests on (1)-(3). The scoped key copy is not in FableWin's locals (evidence/VARIANTS.txt).
// Leaf: ??$find@K@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABK@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"

typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > CLongSetTree;
template CLongSetTree::const_iterator CLongSetTree::find<unsigned long>(const unsigned long&) const;
