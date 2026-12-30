// std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>> std::copy<std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo>>, std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>>>(std::_List_iterator<C
// Leaf: ??$copy@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@0@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581376.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#pragma optimize("s", on)
class CHeroMarriageInfo;
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "stlport/fable_containers.h"
#pragma optimize("y", off)

namespace std {
template <class I, class O> O __fastcall __copy_aux(I first, I last, O result, const __false_type&);   // 0x0058123A
template <class I, class O> O __fastcall copy(I first, I last, O result) { return __copy_aux(first, last, result, __false_type()); }
}
typedef std::list<CHeroMarriageInfo>::iterator TIterator;
typedef std::back_insert_iterator<std::vector<CHeroMarriageInfo> > TOut;
template TOut __fastcall std::copy(TIterator, TIterator, TOut);
