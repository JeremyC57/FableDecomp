// std::__distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last, const input_iterator_tag&) -- STLport 4.6 _iterator_base.h over the
// iterator of set<EClothingSuitPart>: copy first, step it with _Rb_global<bool>::_M_increment until last, counting
// Leaf: ??$__distance@U?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@std@@@std@@YAHABU?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@0@0ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BA9F9, 35 bytes, __cdecl; size-optimised unit.
// Identity: called by _Rb_tree::erase(const key_type&) 0x005BBB34 of that container, which binds this name, and by distance() 0x005BAEAC.
// Callee: _Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
enum EClothingSuitPart;
namespace std {
typedef _Rb_tree_iterator<EClothingSuitPart, _Nonconst_traits<EClothingSuitPart > > _Iterator;
template ptrdiff_t __cdecl __distance<_Iterator>(const _Iterator&, const _Iterator&, const input_iterator_tag&);
}
