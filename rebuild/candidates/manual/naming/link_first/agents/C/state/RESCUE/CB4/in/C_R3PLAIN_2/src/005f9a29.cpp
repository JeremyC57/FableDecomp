// struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> * __fastcall std::uninitialized_fill_n<struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *, unsigned int, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>>>(struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *, unsigned int, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9A29.
// Leaf: ??$uninitialized_fill_n@PAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@IU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@0@PAU10@IABU10@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
namespace std {
struct __false_type { __false_type() { } };
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall uninitialized_fill_n(ForwardIter first, Size n, const T& x)
{
    return __uninitialized_fill_n(first, n, x, __false_type());
}
}
template std::pair<long, CDefPointer<const CHeroAbilityDef> >* __fastcall std::uninitialized_fill_n(std::pair<long, CDefPointer<const CHeroAbilityDef> >*, unsigned int, const std::pair<long, CDefPointer<const CHeroAbilityDef> >&);
