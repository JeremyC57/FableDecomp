// CTimingEventMap_00a54b50::insert_equal(const value_type& v) -- STLport _Rb_tree::insert_equal of C3DAnimationStats' multimap<CCharString, float> TimingEvents: descend to the leaf where v sorts (equal keys go right), then link a new node there through _M_insert
// Leaf: ?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@M@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@M@std@@@2@@2@ABU?$pair@$$CBVCCharString@@M@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54B50, length 93 bytes (+ int3 padding), `ret 8` (hidden iterator result
//   + &v), the result pointer in eax.
// Callers: the landed C3DAnimationStats::InitialiseStats @ 0x00A4EBB0 (call 0x00A4ECF8, "CEventMap::insert @ 0x00A54B50"
//   there) and the copy path @ 0x00A54E50 (call 0x00A54ECB).
// Callees: _Rb_tree::_M_insert(x, y, v, w) @ 0x00A546D0 (thiscall, hidden iterator result first, `w = 0`);
//   CBasicString<char>::operator< @ 0x00429950 (the key compare, see below).
// Layout: Ego_r.pdb C3DAnimationStats::TimingEvents = multimap<CCharString, float>; STLport tree = { _M_header +0,
//   comparator, _M_node_count }, node base { _M_color +0, _M_parent +4, _M_left +8, _M_right +0xC }, key at +0x10.
// Shape: `y = header; x = root; while (x) { y = x; x = comp(key(v), key(x)) ? left(x) : right(x); } return
//   _M_insert(x, y, v);` -- `y = x` is scheduled between the data-pointer compare and its `je`; the hidden result
//   pointer is passed straight through to _M_insert (RVO) and returned. std::less<CCharString> is inline over the
//   out-of-line string compare, whose template body sits in the TU as in retail so that the key's data pointer is read
//   once before the loop (see 0x007ACD30).
// Label correction: the catalog's `_Tree<_Tmap_traits<CCharString,...>>::_Ubound` is propagated (this is insert_equal).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_EQUAL_BODY
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
template std::_Rb_tree<CCharString, std::pair<CCharString const, float>, std::_Select1st<std::pair<CCharString const, float> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, float> > >::iterator std::_Rb_tree<CCharString, std::pair<CCharString const, float>, std::_Select1st<std::pair<CCharString const, float> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, float> > >::insert_equal(const std::pair<CCharString const, float>&);
