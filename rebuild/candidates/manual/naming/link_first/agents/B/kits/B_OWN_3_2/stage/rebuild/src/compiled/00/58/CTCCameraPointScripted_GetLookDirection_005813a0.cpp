// std::copy(CHeroMarriageInfo* first, CHeroMarriageInfo* last, back_insert_iterator<list<CHeroMarriageInfo> > result)
// Leaf: ??$copy@PAVCHeroMarriageInfo@@V?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@std@@@std@@YI?AV?$back_insert_iterator@V?$list@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@PAVCHeroMarriageInfo@@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005813A0, 28 bytes, `ret 8`: the hidden result in ecx, `first` in edx (both passed on), last and the iterator pushed.
// Identity: its only caller CTCHeroStats::OnSerialise 0x0057E2F1 binds this name. STLport 4.6 _algobase.h copy; the form of the landed 0x007B52B0.
//   Was the propagated label CTCCameraPointScripted::GetLookDirection.
// Callee: __copy_aux(first, last, result, const __false_type&) 0x00581266, declared only.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroMarriageInfo.h"
#pragma optimize("s", on)
namespace std {
template<class _InputIter,class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter first,_InputIter last,_OutputIter result,const __false_type&);   // 0x00581266
template<class _InputIter,class _OutputIter>
_OutputIter __fastcall copy(_InputIter first,_InputIter last,_OutputIter result)
{
    return __copy_aux(first,last,result,__false_type());
}
template back_insert_iterator<list<CHeroMarriageInfo> > __fastcall
copy<CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> > >(
    CHeroMarriageInfo*,CHeroMarriageInfo*,back_insert_iterator<list<CHeroMarriageInfo> >);
}
