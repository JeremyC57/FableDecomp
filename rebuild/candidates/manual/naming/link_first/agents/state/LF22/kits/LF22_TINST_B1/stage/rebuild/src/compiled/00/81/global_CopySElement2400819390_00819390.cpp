// struct std::pair<enum EHeroMorphType, class CTextureMorphEntry> * __fastcall std::__copy<struct std::pair<enum EHeroMorphType, class CTextureMorphEntry> *, struct std::pair<enum EHeroMorphType, class 
// Leaf: ??$__copy@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@PAU12@H@std@@YIPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00819390; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x0081D920 (CTextureMorphEntry>>>::resize) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Copy_SElement24_00819390@@YIPAUSElement24@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
// Model: the caller 0x0081D920's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#ifndef _MSC_VER
#define __fastcall
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE __declspec(noinline)
#endif
enum EHeroMorphType { MORPH_NONE };
enum ECompositeBlendType { BLEND_NONE };
class CTextureMorphEntry { public: EHeroMorphType MorphType; long TextureLayer,ReplacingTextureIndex,BankIndex; ECompositeBlendType Blend; };
namespace std {
template<class A,class B>struct pair{A first;B second;};
}
namespace std {
struct random_access_iterator_tag {};
template<class T> class allocator {};
template<class V,class Al> class _STLP_alloc_proxy:public Al { public: V _M_data; };
template<class T,class Al> class _Vector_base { public:T* _M_start;T* _M_finish;_STLP_alloc_proxy<T*,Al> _M_end_of_storage; };
template<class Iter,class Out,class Distance> NOINLINE Out __fastcall __copy(Iter first,Iter last,Out result,const random_access_iterator_tag&,Distance*) { for(Distance n=last-first;n>0;--n,++first,++result)*result=*first;return result; }
template<class T,class Al=allocator<T> > class vector:public _Vector_base<T,Al> { public: typedef T* iterator; typedef unsigned int size_type; iterator begin(){return this->_M_start;}iterator end(){return this->_M_finish;} size_type size()const{return size_type(this->_M_finish-this->_M_start);} void _M_fill_insert(iterator,unsigned int,const T&); iterator erase(iterator first,iterator last){iterator result=__copy(last,end(),first,random_access_iterator_tag(),(int*)0);this->_M_finish=result;return first;}void resize(size_type n,const T& x){if(n<size()){erase(begin()+n,end());}else _M_fill_insert(end(),n-size(),x);} };
}
typedef std::pair<EHeroMorphType,CTextureMorphEntry> Element;
template std::pair<EHeroMorphType, CTextureMorphEntry> * __fastcall std::__copy<std::pair<EHeroMorphType, CTextureMorphEntry> *, std::pair<EHeroMorphType, CTextureMorphEntry> *, int>(std::pair<EHeroMorphType, CTextureMorphEntry> *, std::pair<EHeroMorphType, CTextureMorphEntry> *, std::pair<EHeroMorphType, CTextureMorphEntry> *, std::random_access_iterator_tag const &, int *);
