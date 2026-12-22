// void __fastcall std::__push_heap<struct std::pair<unsigned long, class CDefClassBase::CSubDefInfo> *, int, struct std::pair<unsigned long, class CDefClassBase::CSubDefInfo>, class CKeyPairCompareLess<
// Leaf: ??$__push_heap@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@HU12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@HHU10@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B1CA0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x009B2F30 (CDefClassBase::CSubDefInfo>>) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$_Push_heap@PAU?$pair@KUCTextureMorph@CRandomAppearanceMorph@N009b1ca0@@@N009b1ca0@@HU12@U?$CKeyPairCompareL....
// Model: the caller 0x009B2F30's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CDefClassBase { public: class CSubDefInfo { public: long DefIndex,OriginalParentDefIndex; }; };
#ifndef _MSC_VER
#define __fastcall
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE __declspec(noinline)
#endif
namespace std {
template<class A,class B> struct pair { A first; B second; pair():first(A()),second(B()) {} pair(const pair& other):first(other.first),second(other.second) {} };
}
template<class K,class V> class CKeyPairCompareLess { public: bool operator()(const std::pair<K,V>& a,const std::pair<K,V>& b) const { return a.first<b.first; } };
namespace std {
template<class Iter,class Distance,class T,class Compare> NOINLINE void __fastcall __push_heap(Iter first,Distance hole,Distance top,T value,Compare comp) { Distance parent=(hole-1)/2; while(hole>top && comp(*(first+parent),value)) { *(first+hole)=*(first+parent); hole=parent; parent=(hole-1)/2; } *(first+hole)=value; }
template<class Iter,class Distance,class T,class Compare> void __fastcall __adjust_heap(Iter first,Distance hole,Distance length,T value,Compare comp) { Distance top=hole; Distance secondChild=2*hole+2; while(secondChild<length) { if(comp(*(first+secondChild),*(first+secondChild-1))) --secondChild; *(first+hole)=*(first+secondChild); hole=secondChild; secondChild=2*(secondChild+1); } if(secondChild==length) { *(first+hole)=*(first+secondChild-1); hole=secondChild-1; } __push_heap(first,hole,top,value,comp); }
}
typedef std::pair<unsigned long,CDefClassBase::CSubDefInfo> Element;
typedef CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> Compare;

template void __fastcall std::__push_heap<std::pair<unsigned long, CDefClassBase::CSubDefInfo> *, int, std::pair<unsigned long, CDefClassBase::CSubDefInfo>, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >(std::pair<unsigned long, CDefClassBase::CSubDefInfo> *, int, int, std::pair<unsigned long, CDefClassBase::CSubDefInfo>, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo>);
