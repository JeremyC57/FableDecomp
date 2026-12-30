// std::_Rb_tree::find(const key_type& k) const -- map<long, long> lookup (STLport 4.6, const_iterator, the const overload): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Const_traits@U?$pair@$$CBJJ@std@@@2@@1@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E7C40, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Identity (sweep2 1b, owner decision 1b): callers CGameScriptInterface::GetTimer 0x6E7710 [QBE, const] and the out-of-line map::find forwarder 0x6E7CB0 (name-set constness in brackets); Ego_r.pdb CGameScriptInterface::ScriptTimers is map<long,long>
//   The catalog name CRetailTree_longkey::find was a generated stand-in shared by every byte-identical body of this shape; retail has no
//   identical-code folding, so each address is one instantiation (value type and constness).
// Form: as row 0x00738BB0 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#define FABLE_RETAIL_STLP_TREE_MFIND_LONG_LONG_SIZE_BODY   // the copy of _M_find<long> as in its home 0x00592F92
#include "engine/EWeaponClass.h"
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<std::pair<long const, long>, std::_Const_traits<std::pair<long const, long> > > std::_Rb_tree<long, std::pair<long const, long>, std::_Select1st<std::pair<long const, long> >, std::less<long>, std::allocator<std::pair<long const, long> > >::find<long>(long const &) const;
