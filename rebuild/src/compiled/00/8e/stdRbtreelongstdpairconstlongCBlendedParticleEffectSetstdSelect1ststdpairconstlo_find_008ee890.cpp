// std::_Rb_tree::find(const key_type& k) const -- map<long, CBlendedParticleEffectSet> lookup (STLport 4.6, const_iterator, the const overload): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Select1st@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@U?$_Const_traits@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@2@@1@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EE890, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Identity (sweep2 1b, owner decision 1b): callers CMaterialDef::GetBlendedSwordHitEffect 0x8EE790 [QBE, const] (name-set constness in brackets); Ego_r.pdb CMaterialDef::BlendedSwordHitEffects is map<long,CBlendedParticleEffectSet>
//   The catalog name CRetailTree_longkey::find was a generated stand-in shared by every byte-identical body of this shape; retail has no
//   identical-code folding, so each address is one instantiation (value type and constness).
// Shape: STLport 4.6 `const_iterator find(const key_type& __x) const { return const_iterator(_M_find(__x)); }` with _M_find inlined: walk keeping the last node not
//   less than k, then the header when nothing was found or k < key(y). Mapped types are opaque (find never reads them).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "engine/CBlendedParticleEffectSet.h"
#include "stlport/fable_map.h"
typedef std::pair<const long, CBlendedParticleEffectSet> TEntry;
typedef std::_Rb_tree<long, TEntry, std::_Select1st<TEntry>, std::less<long>, std::allocator<TEntry> > TTree;
template TTree::const_iterator TTree::find<long>(const long&) const;
