// std::_Rb_tree::find(const _KT& k) const -- set<CThing*> lookup (STLport 4.6, the const member-template find): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@PAVCThing@@@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QBE?AU?$_Rb_tree_iterator@PAVCThing@@U?$_Const_traits@PAVCThing@@@std@@@1@ABQAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079F210, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); keys compare unsigned (`jb` / `jae`).
// Identity: Ego_r.pdb CTCPhysicalShieldSpell::AllowReactionAttackers is set<CThing*>; callers CTCPhysicalShieldSpell::GetAllowReactionsOnHit 0x0079DD80 and
//   AllowReactionsOnHitFromAttacker 0x0079E580.
// Constness: a set has only the const find (STLport 4.6 _set.h `template <class _KT> iterator find(const _KT& __x) const { return _M_t.find(__x); }`).
//   Its copy that nobody calls stands at 0x0079F3F0 (22 bytes) and calls this function, as 0x00616B70 does for 0x00616580 and 0x00B2EBF0 for 0x00B2EB20.
//   The bytes of the const and the other find are the same; the PDBs were built with another library and list neither.
// Form: as rows 0x00616580 and 0x00B2EB20 (the same template function), shared header.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
class CThing;
typedef std::_Rb_tree<CThing*, CThing*, std::_Identity<CThing*>, std::less<CThing*>, std::allocator<CThing*> > CThingTree;
template CThingTree::const_iterator CThingTree::find<CThing*>(CThing* const&) const;
