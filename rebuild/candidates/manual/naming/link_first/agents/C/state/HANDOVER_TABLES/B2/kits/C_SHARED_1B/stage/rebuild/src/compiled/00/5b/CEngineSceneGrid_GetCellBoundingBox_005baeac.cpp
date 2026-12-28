// std::distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last) -- STLport 4.6 _iterator_base.h over the iterator of
// set<EClothingSuitPart>: forward to __distance with an input_iterator_tag
// Leaf: ??$distance@U?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@std@@@std@@YAHABU?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BAEAC, 24 bytes, __cdecl; size-optimised unit; nothing in Fable.exe refers to it.
// Identity: its one callee is __distance 0x005BA9F9, whose other caller is _Rb_tree::erase(const key_type&) 0x005BBB34 of that container.
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
enum EClothingSuitPart;
namespace std {
typedef _Rb_tree_iterator<EClothingSuitPart, _Nonconst_traits<EClothingSuitPart > > _Iterator;
template ptrdiff_t distance<_Iterator>(const _Iterator&, const _Iterator&);
}
