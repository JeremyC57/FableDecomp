// std::_Rb_tree<CCharString, pair<const CCharString, EGameAction>, _Select1st, less<CCharString> >::erase(const CCharString& k) -- erase every node keyed k: equal_range, count the range, erase it, return the count
// Retail: Fable.exe (TLC, VC7.1) @ 0x00475BF6, 69 bytes, `ret 4`.
// Callers: CPersistContext::TransferMap<CCharString, long> @ 0x0047550F (call 0x004756A2; landed, names this
// "erase(key)" of its map<CCharString, long>).
// Callees: equal_range(const key&) @ 0x00475CDD (pair<iterator, iterator> through a hidden pointer),
// distance(const iterator&, const iterator&) @ 0x00475C3B (__cdecl: STLport `_STLP_CALL`, the __distance loop over
// _Rb_global<bool>::_M_increment 0x004292C0), erase(iterator first, iterator last) @ 0x00475C5E.
// Shape: STLport 4.x `pair<iterator,iterator> p = equal_range(x); size_type n = distance(p.first, p.second);
// erase(p.first, p.second); return n;` -- the iterators have user copy constructors, so the by-value erase arguments
// are built in their slots, the first one in the distance call's not-yet-popped argument slot (`add esp,4`).
// Tree TU settings: frame pointer kept, size-optimised (`optimize("y",off)` + `("s",on)`, as 0x0047550F).
// Label correction: catalog "RBTree_TraverseAndCompare_Copy" is a guess.
// Leaf: ?erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAEIABVCCharString@@@Z
// Name: the tree is the one whose equal_range 0x00475CDD and range erase 0x00475C5E are landed (value pair<const CCharString, EGameAction>).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
namespace std {
template <class _InputIterator>
int __cdecl distance(const _InputIterator& __first, const _InputIterator& __last);   // 0x00475C3B, out of line
}
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

enum EGameAction { EGameAction_Force32 = 0x7fffffff };

typedef std::_Rb_tree<CCharString, std::pair<const CCharString, EGameAction>, std::_Select1st<std::pair<const CCharString, EGameAction> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, EGameAction> > > CGameActionTree;
template <> std::pair<CGameActionTree::iterator, CGameActionTree::iterator> CGameActionTree::equal_range(const CCharString& key);   // 0x00475CDD, out of line
template unsigned int CGameActionTree::erase(const CCharString& key);
