// void __fastcall std::__unguarded_linear_insert<struct std::pair<unsigned long, class CSkeletalMorphs::CEntry> *, struct std::pair<unsigned long, class CSkeletalMorphs::CEntry>, class CKeyPairCompareLe
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@KVCEntry@CSkeletalMorphs@@@std@@U12@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@std@@YIXPAU?$pair@KVCEntry@CSkeletalMorphs@@@0@U10@V?$CKeyPairCompareLess@KVCEntry@CSkeletalMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819A60; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x0081C5F0 (CSkeletalMorphs::CEntry>>) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__unguarded_linear_insert@PAU?$pair@KVCSoundPair@@@std@@U12@V?$CKeyPairCompareLess@KVCSoundPair@@@@@std@@YI....
// Model: the caller 0x0081C5F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0081BE80 binds this address as ?__unguarded_linear_insert@std@@YIXPAU?$pair@KUSPayload8@@@1@U21@UCKeyPairCompareLess@1@@Z
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CDefString { public: long TablePos; };
class CSkeletalMorphs { public: class CEntry { public: CDefString MorphName; short Priority; bool SupressesLowerMorphs; }; };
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
template<class Iter,class Distance,class T,class Compare> NOINLINE void __fastcall __adjust_heap(Iter first,Distance hole,Distance length,T value,Compare comp) { Distance top=hole; Distance secondChild=2*hole+2; while(secondChild<length) { if(comp(*(first+secondChild),*(first+secondChild-1))) --secondChild; *(first+hole)=*(first+secondChild); hole=secondChild; secondChild=2*(secondChild+1); } if(secondChild==length) { *(first+hole)=*(first+secondChild-1); hole=secondChild-1; } __push_heap(first,hole,top,value,comp); }
}
template<class T> struct IterValue {};
template<class T> struct IterValue<T*> { typedef T type; };
namespace std {
template<class T> inline void swap(T& a,T& b) { T tmp=a; a=b; b=tmp; }
template<class Iter,class T,class Compare> Iter __fastcall __unguarded_partition(Iter first,Iter last,T pivot,Compare comp) { for(;;) { while(comp(*first,pivot)) ++first; --last; while(comp(pivot,*last)) --last; if(!(first<last)) return first; swap(*first,*last); ++first; } }
template<class Iter,class T,class Compare> void __fastcall __pop_heap_aux(Iter first,Iter last,T*,Compare comp) { T value=*(last-1); *(last-1)=*first; __adjust_heap(first,0,int(last-first-1),value,comp); }
template<class Iter,class Compare> NOINLINE void __fastcall __make_heap(Iter first,Iter last,Compare comp,int*,void*) { if(last-first<2) return; int length=int(last-first); int parent=(length-2)/2; for(;;) { __adjust_heap(first,parent,length,*(first+parent),comp); if(parent==0) return; --parent; } }
template<class Iter,class T,class Compare> NOINLINE void __fastcall __unguarded_linear_insert(Iter last,T value,Compare comp) { Iter next=last; --next; while(comp(value,*next)) { *last=*next;last=next;--next; } *last=value; }
struct __false_type {};
struct random_access_iterator_tag {};
template<class Iter,class Out,class Distance> NOINLINE Out __fastcall __copy_backward(Iter first,Iter last,Out result,const random_access_iterator_tag&,Distance*) { for(Distance n=last-first;n>0;--n) *--result=*--last; return result; }
template<class Iter,class T,class Compare> inline void __linear_insert(Iter first,Iter last,T*,Compare comp) { T value=*last; if(comp(value,*first)) { __copy_backward(first,last,last+1,random_access_iterator_tag(),(int*)0); *first=value; } else __unguarded_linear_insert(last,value,comp); }
template<class Iter,class Compare> void __fastcall __insertion_sort(Iter first,Iter last,Compare comp) { if(first==last) return; for(Iter i=first+1;i!=last;++i) __linear_insert(first,i,(typename IterValue<Iter>::type*)0,comp); }
}
namespace std {
template<class Iter,class Compare> NOINLINE void __fastcall __sort_heap(Iter first,Iter last,Compare comp) { while(last-first>1) { __pop_heap_aux(first,last,(typename IterValue<Iter>::type*)0,comp); --last; } }
template<class Iter,class Compare> void __fastcall __partial_sort(Iter first,Iter middle,Iter last,Compare comp,int*) { __make_heap(first,middle,comp,(int*)0,(void*)0); for(Iter i=middle;i<last;++i) if(comp(*i,*first)) { typename IterValue<Iter>::type value=*i; *i=*first; __adjust_heap(first,0,int(middle-first),value,comp); } __sort_heap(first,middle,comp); }
}
typedef std::pair<unsigned long,CSkeletalMorphs::CEntry> Element;
typedef CKeyPairCompareLess<unsigned long,CSkeletalMorphs::CEntry> Compare;

template void __fastcall std::__unguarded_linear_insert<std::pair<unsigned long, CSkeletalMorphs::CEntry> *, std::pair<unsigned long, CSkeletalMorphs::CEntry>, CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry> >(std::pair<unsigned long, CSkeletalMorphs::CEntry> *, std::pair<unsigned long, CSkeletalMorphs::CEntry>, CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry>);
