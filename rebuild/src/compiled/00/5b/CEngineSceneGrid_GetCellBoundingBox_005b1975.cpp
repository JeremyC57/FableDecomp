// std::distance(const _Rb_tree_iterator<..>& first, const _Rb_tree_iterator<..>& last) -- STLport 4.6 _iterator_base.h over the iterator of
// map<NUISystem::CComponent*, NUISystem::CList*>: forward to __distance with an input_iterator_tag
// Leaf: ??$distance@U?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B1975, 24 bytes, __cdecl; size-optimised unit; nothing in Fable.exe refers to it.
// Identity: its one callee is __distance 0x005B155A, whose other caller is _Rb_tree::erase(const key_type&) 0x005B27D6 of that container.
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
#pragma optimize("s", on)                                       // below the include: the header's own inline functions stay as their homes have them
namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef _Rb_tree_iterator<pair<NUISystem::CComponent* const, NUISystem::CList*>, _Nonconst_traits<pair<NUISystem::CComponent* const, NUISystem::CList*> > > _Iterator;
template ptrdiff_t distance<_Iterator>(const _Iterator&, const _Iterator&);
}
