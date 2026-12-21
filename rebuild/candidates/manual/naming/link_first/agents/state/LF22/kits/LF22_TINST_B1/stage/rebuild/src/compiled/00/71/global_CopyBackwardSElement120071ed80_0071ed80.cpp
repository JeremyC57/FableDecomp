// struct std::pair<class CSkeletalMorphs::CEntry, float> * __fastcall std::__copy_backward<struct std::pair<class CSkeletalMorphs::CEntry, float> *, struct std::pair<class CSkeletalMorphs::CEntry, float
// Leaf: ??$__copy_backward@PAU?$pair@VCEntry@CSkeletalMorphs@@M@std@@PAU12@H@std@@YIPAU?$pair@VCEntry@CSkeletalMorphs@@M@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071ED80; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x007212D0 (CIsSkeletalMorphLowerPriorityThan>) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CopyBackward_SElement12_0071ed80@@YIPAUSElement12@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
// Model: the caller 0x007212D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CDefString{public:long TablePos;};
class CSkeletalMorphs{public:class CEntry{public:CDefString MorphName;short Priority;bool SupressesLowerMorphs;};};
namespace std{
template<class X,class Y>struct pair{
    typedef X first_type;typedef Y second_type;X first;Y second;
    pair():first(X()),second(Y()){}
    pair(const X&x,const Y&y):first(x),second(y){}
    template<class A,class B>pair(const pair<A,B>&p):first(p.first),second(p.second){}
    pair(const pair&p):first(p.first),second(p.second){}
};
struct input_iterator_tag{};
struct forward_iterator_tag:public input_iterator_tag{};
struct bidirectional_iterator_tag:public forward_iterator_tag{};
struct random_access_iterator_tag:public bidirectional_iterator_tag{};
}
class CIsSkeletalMorphLowerPriorityThan{
public:bool operator()(const std::pair<CSkeletalMorphs::CEntry,float>&x,const std::pair<CSkeletalMorphs::CEntry,float>&y)const{return x.first.Priority<y.first.Priority;}
};
namespace std{
#pragma auto_inline(off)
template<class I,class O,class D>O __fastcall __copy_backward(I first,I last,O result,const random_access_iterator_tag&,D*){
    for(D n=last-first;n>0;--n)*--result=*--last;return result;
}
#pragma auto_inline(on)
template<class I,class T,class C>void __fastcall __unguarded_linear_insert(I,T,C);
template<class I,class O>inline O __fastcall copy_backward(I first,I last,O result){return __copy_backward(first,last,result,random_access_iterator_tag(),(int*)0);}
template<class I,class T,class C>inline void __fastcall __linear_insert(I first,I last,T value,C compare){
    if(compare(value,*first)){copy_backward(first,last,last+1);*first=value;}
    else __unguarded_linear_insert(last,value,compare);
}
template<class I,class C>void __fastcall __insertion_sort(I first,I last,C compare){
    if(first==last)return;
    for(I current=first+1;current!=last;++current)__linear_insert(first,current,*current,compare);
}
}
template std::pair<CSkeletalMorphs::CEntry, float> * __fastcall std::__copy_backward<std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> *, int>(std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> *, std::pair<CSkeletalMorphs::CEntry, float> *, std::random_access_iterator_tag const &, int *);
