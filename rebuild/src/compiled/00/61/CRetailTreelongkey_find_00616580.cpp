// std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::find<long>(long const &) const -- STLport 4.6.1 const find(const _KT&): _M_find inlined
// Retail: Fable.exe (TLC, VC7.1) @ 0x00616580, 71 bytes, `ret 8` (hidden const_iterator result + key reference).
// Types (NFB15, 2026-12-08; DEF59 q_b0082afa0, NFB12 B_ANSWERS): set<long>'s tree, the const member-template find<long>. Sources: (1) every
//   receiver of this address is a set<long> in Ego_r.pdb / FableWin.pdb (CThingMapManager::ActiveGameMaps, CTCWife::ThingsSeenThePlayerWear,
//   CTCCameraPointScriptedSpline::ValidAnimList) and each caller passes a long key; (2) the genuine STLport 4.6.1 _tree.h 457-459 member-template
//   find under _STLP_MEMBER_TEMPLATES (VC7.1: set), reached through _set.h 171-173's forwarding find<_KT> (FABLE_RETAIL_STLP_SET_FIND_TEMPLATE);
//   the landed real-typed callers reference exactly this spelling (B's 0x005FE840, A's 0x006D1250 and 0x0075D8B0; retail's other site,
//   IsGameMapActive 0x00637E40, has no row).
//   (3) exclusion: retail keeps 56 byte-identical copies of this body (no ICF), so this address is one instantiation; the other set<long>
//   copy 0x00B2EB20 is find<unsigned long> (NFB1). Neither PDB set lists the member template (inline there), so the spelling is the
//   repo's STLport form (EXTRA_RULES 2026-11-20).
// Was the made-up ?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z (a row-local VC6-style tree model; no Leaf line). The body is unchanged:
//   VC7.1 emits the same 71 bytes for the STLport tree, as the landed 0x00B2EB20 row (same model) shows.
// Model: the shared stlport/fable_map.h tree with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY (the STLport 4.6.1 const member-template
//   find, _M_find inlined); explicit instantiation emits the member as its own COMDAT, as retail kept every used inline member (no /OPT:REF).
// Leaf: ??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"

typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > CLongSetTree;
template CLongSetTree::const_iterator CLongSetTree::find<long>(const long&) const;
