// void __fastcall std::__insertion_sort<struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>>(struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, struct std::pair<enum EBodyLocation, class CWoundMorphs::CEntry> *, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00758FC0.
// Flags: /O2 /Oy /Gr
// Leaf: ??$__insertion_sort@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@Z
// Layout: retail stride 44; first dword key, remaining 10 dwords copied by rep movsd.
#include "fable_compiler.h"
#include "engine/CWoundMorphs.h"
namespace std {
template<class T, class C> inline void Unguarded(T* last,T value,C comp) {
 T* next=last; --next;
 while(comp(value,*next)) { *last=*next; last=next; --next; }
 *last=value;
}
template<class T> FABLE_FORCEINLINE T* CopyBackward(T* first,T* last,T* result) {
 for(int count=last-first; count>0; --count) *--result=*--last;
 return result;
}
template <class RandomIter, class Compare> void __fastcall __insertion_sort(RandomIter first, RandomIter last, Compare comp) {
 if(first==last)return;
 for(RandomIter i=first+1;i!=last;++i) {
  std::pair<EBodyLocation, CWoundMorphs::CEntry> value=*i;
  if(comp(value,*first)) {CopyBackward(first,i,i+1); *first=value;}
  else Unguarded(i,value,comp);
 }
}
}
template void __fastcall std::__insertion_sort(std::pair<EBodyLocation, CWoundMorphs::CEntry>*, std::pair<EBodyLocation, CWoundMorphs::CEntry>*, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry>);
