// std::__push_heap over std::pair<long, CCountedPointer<CRegionConnectionNode> >
// Flags: /Gr
// Leaf: ??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Spellings unified: own ??$_Push_heap@U?$pair@HU?$CCountedPointer@UCFaction@FableHeap_00828160@@@FableHeap_00828160@@@FableHeap_00828160@@UCKeyPairCompareLess@2@@FableHeap_00828160@@YIXPAU?$pair@HU?$CCountedPointer@UCFaction@FableHeap_00828160@@@FableHeap_00828160@@@0@HHU10@UCKeyPairCompareLess@0@@Z -> ??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00828160@@@FableHeap_00828160@@@FableHeap_00828160@@UCKeyPairCompareLess@2@@FableHeap_00828160@@YIXPAU?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00828160@@@FableHeap_00828160@@@0@HHU10@UCKeyPairCompareLess@0@@Z
// Layout: 12-byte keyed counted pointer; count+0, callback+4, Data+8; oracle signed key comparison.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA             // Data cleared before Info, as in Fable.exe (0x00510BF0)
#include "engine/CCountedPointer.h"
class CRegionConnectionNode;
namespace std {
template<class K,class V> struct pair { K first;V second;pair(){}pair(const pair& p):first(p.first),second(p.second){} };
}
typedef std::pair<long,CCountedPointer<CRegionConnectionNode> > CKeyedCountedPointer;
template<class K,class V> class CKeyPairCompareLess { public: int state;bool operator()(const CKeyedCountedPointer&a,const CKeyedCountedPointer&b)const{return a.first<b.first;} };

namespace std {
template<class It,class D,class T,class C> void __fastcall __push_heap(It first,D hole,D top,T value,C comp) {
 int parent=(hole-1)/2;
 while(hole>top && comp(first[parent],value)) {
  first[hole]=first[parent];hole=parent;parent=(hole-1)/2;
 }
 first[hole]=value;
}
template<class T,class C> void _Adjust_heap(T* first,int hole,int length,T value,C comp) {
 int top=hole;int second=2*hole+2;
 while(second<length){
  if(comp(first[second],first[second-1]))--second;
  first[hole]=first[second];hole=second;second=2*(second+1);
 }
 if(second==length){first[hole]=first[second-1];hole=second-1;}
 __push_heap(first,hole,top,value,comp);
}
template<class T,class C> inline void _Pop_heap(T* first,T* last,T* dest,T value,C comp) {
 *dest=*first;_Adjust_heap(first,0,int(last-first),value,comp);
}
template<class T,class C> void sort_heap(T* first,T* last,C comp) {
 for(;last-first>1;--last)_Pop_heap(first,last-1,last-1,*(last-1),comp);
}
template void __fastcall __push_heap(CKeyedCountedPointer*,int,int,CKeyedCountedPointer,CKeyPairCompareLess<long,CCountedPointer<CRegionConnectionNode> >);
}