// std::__copy_aux(CHeroMarriageInfo* first, CHeroMarriageInfo* last, back_insert_iterator<list<CHeroMarriageInfo> > result, const __false_type&)
// Leaf: ??$__copy_aux@PAVCHeroMarriageInfo@@V?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@std@@@std@@YI?AV?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@PAVCHeroMarriageInfo@@0V10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581266, 30 bytes, `ret 0Ch`: the hidden result in ecx, `first` in edx (passed on), last, the iterator and the tag pushed.
// Identity: STLport 4.6 _algobase.h; its only caller is std::copy 0x005813A0 and it calls only std::__copy 0x005810DA with an iterator tag and a null _Distance*.
//   Was the propagated label pair<unsigned short, unsigned short>.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)
namespace std {
template<> back_insert_iterator<list<CHeroMarriageInfo> > __fastcall __copy(CHeroMarriageInfo*,CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> >,
    const random_access_iterator_tag&,int*);                                   // 0x005810DA, declared only
template<class _InputIter,class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter first,_InputIter last,_OutputIter result,const __false_type&)
{
    return __copy(first,last,result,random_access_iterator_tag(),(int*)0);
}
template back_insert_iterator<list<CHeroMarriageInfo> > __fastcall
__copy_aux<CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> > >(
    CHeroMarriageInfo*,CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> >,const __false_type&);
}
