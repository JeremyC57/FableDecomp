// std::_Rb_tree::find(const key_type& k) const -- map<long, CShopItem> lookup (STLport 4.6, const_iterator, the const overload): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCShopItem@@@std@@U?$_Select1st@U?$pair@$$CBJVCShopItem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCShopItem@@@std@@U?$_Const_traits@U?$pair@$$CBJVCShopItem@@@std@@@2@@1@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00777170, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); keys compare signed (`jl` / `jge`).
// Identity (sweep2 1b, owner decision 1b): callers CTCShop::GetMaxStock 0x7726B0 / 0x772720, GetDaysTillRestock 0x772790, GetCurrentBasicPrice 0x7727E0 [all QBE, const] (name-set constness in brackets); Ego_r.pdb CTCShop::Stock is map<long,CShopItem>; its non-const twin is 0x777120
//   The catalog name CRetailTree_longkey::find was a generated stand-in shared by every byte-identical body of this shape; retail has no
//   identical-code folding, so each address is one instantiation (value type and constness).
// Shape: STLport 4.6 `const_iterator find(const key_type& __x) const { return const_iterator(_M_find(__x)); }` with _M_find inlined: walk keeping the last node not
//   less than k, then the header when nothing was found or k < key(y). Explicit instantiation of the shared stlport/fable_map.h body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY
#include "stlport/fable_map.h"
#include "engine/CShopItem.h"
namespace std {
typedef _Rb_tree<long, pair<long const, CShopItem>, _Select1st<pair<long const, CShopItem> >, less<long>, allocator<pair<long const, CShopItem> > > CStockTree;
template CStockTree::const_iterator CStockTree::find<long>(long const&) const;
}
