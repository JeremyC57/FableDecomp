// std::__distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last, const input_iterator_tag&) -- STLport 4.6 _iterator_base.h over the
// iterator of map<NUISystem::CComponent*, NUISystem::CList*>: copy first, step it with _Rb_global<bool>::_M_increment until last, counting
// Leaf: ??$__distance@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@0@0ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B155A, 35 bytes, __cdecl; size-optimised unit.
// Identity: called by _Rb_tree::erase(const key_type&) 0x005B27D6 of that container, which binds this name, and by distance() 0x005B1975.
// Callee: _Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef _Rb_tree_iterator<pair<NUISystem::CComponent* const, NUISystem::CList*>, _Nonconst_traits<pair<NUISystem::CComponent* const, NUISystem::CList*> > > _Iterator;
template ptrdiff_t __cdecl __distance<_Iterator>(const _Iterator&, const _Iterator&, const input_iterator_tag&);
}
