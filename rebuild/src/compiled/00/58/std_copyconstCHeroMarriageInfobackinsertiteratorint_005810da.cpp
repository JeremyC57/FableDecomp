// std::__copy(CHeroMarriageInfo* first, CHeroMarriageInfo* last, back_insert_iterator<list<CHeroMarriageInfo> > result, const random_access_iterator_tag&, int*) -- append [first, last) of a marriage array to a list
// Leaf: ??$__copy@PAVCHeroMarriageInfo@@V?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@PAVCHeroMarriageInfo@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005810DA, 58 bytes, `ret 10h`: the hidden result in ecx, `first` in edx, then last, the iterator, the tag and the null _Distance*.
// Callee: list<CHeroMarriageInfo>::push_back(const CHeroMarriageInfo&) 0x0058056F. Only caller: std::__copy_aux 0x00581266, whose iterator is CHeroMarriageInfo* (not const).
// Shape: the shared STLport 4.6 body (stlport/fable_containers.h); the count `last - first` stays in the dead `last` slot. Frame-pointer size unit.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26     // push_back 0x0058056F, declared only
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
template back_insert_iterator<list<CHeroMarriageInfo> > __fastcall
__copy<CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> >,int>(
    CHeroMarriageInfo*,CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> >,const random_access_iterator_tag&,int*);
}
