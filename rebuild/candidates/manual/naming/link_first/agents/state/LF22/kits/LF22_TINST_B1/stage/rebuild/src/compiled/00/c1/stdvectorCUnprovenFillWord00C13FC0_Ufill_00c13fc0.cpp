// public: struct PKCStreamRequest ** __thiscall std::vector<struct PKCStreamRequest *, class std::allocator<struct PKCStreamRequest *>>::_Ufill(struct PKCStreamRequest **, unsigned int, struct PKCStream
// Leaf: ?_Ufill@?$vector@PAUPKCStreamRequest@@V?$allocator@PAUPKCStreamRequest@@@std@@@std@@QAEPAPAUPKCStreamRequest@@PAPAU3@IABQAU3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13FC0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00C14080 (*>>::_Insert_n) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_Ufill@?$vector@VCUnprovenFillWord_00C13FC0@@V?$allocator@VCUnprovenFillWord_00C13FC0@@@std@@@std@@IAEPAVCUnp....
// Model: the caller 0x00C14080's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
#include <new>
#ifdef _MSC_VER
extern "C" __declspec(dllimport) void* __cdecl memmove(void*,const void*,size_t);
#else
#include <string.h>
#endif
#ifndef _MSC_VER
#define __fastcall
#define __forceinline inline
#define NOINLINE __attribute__((noinline))
#define NORETURN __attribute__((noreturn))
#else
#define NOINLINE __declspec(noinline)
#define NORETURN __declspec(noreturn)
#endif
namespace std{
template<class T>class allocator{public:T* allocate(unsigned int n){return (T*)operator new(n*sizeof(T));}void deallocate(T* p,unsigned int){operator delete(p);}unsigned int max_size()const{return 0xffffffffU/(unsigned int)sizeof(T);}};
template<class T>FABLE_FORCEINLINE T* copy(T* first,T* last,T* result){unsigned int n=(unsigned int)(last-first);return (T*)memmove(result,first,n*sizeof(T))+n;}
template<class T>NOINLINE void __fastcall fill(T* first,T* last,const T& value){for(;first!=last;++first)*first=value;}
struct _Scalar_ptr_iterator_tag{};
template<class _BidIt1,class _BidIt2>inline _BidIt2 _Copy_backward(_BidIt1 _First,_BidIt1 _Last,_BidIt2 _Dest,_Scalar_ptr_iterator_tag){int _Off=_Last-_First;return ((_BidIt2)memmove(&*_Dest-_Off,&*_First,_Off*sizeof(*_First)));}
template<class _BidIt1,class _BidIt2>NOINLINE _BidIt2 __fastcall copy_backward(_BidIt1 _First,_BidIt1 _Last,_BidIt2 _Dest){return (_Copy_backward(_First,_Last,_Dest,_Scalar_ptr_iterator_tag()));}
template<class T,class A=allocator<T> >class vector{public:typedef T* iterator;typedef unsigned int size_type;A _Alval;T* _Myfirst;T* _Mylast;T* _Myend;
size_type size()const{return _Myfirst==0?0:(size_type)(_Mylast-_Myfirst);}size_type capacity()const{return _Myfirst==0?0:(size_type)(_Myend-_Myfirst);}size_type max_size()const{return _Alval.max_size();}
NORETURN void _Xlen();
NOINLINE T* _Ucopy(T* first,T* last,T* result){return copy(first,last,result);}
NOINLINE T* _Ufill(T* first,size_type n,const T& value){T* out=first;for(size_type i=n;i>0;--i,++out)*out=value;return first+n;}
void _Insert_n(iterator where,size_type count,const T& value);
};
template<class T,class A>void vector<T,A>::_Insert_n(iterator where,size_type count,const T& value){T copyValue=value;size_type newCapacity=capacity();if(count==0)return;
if(max_size()-size()<count)_Xlen();
if(newCapacity<size()+count){newCapacity=max_size()-newCapacity/2<newCapacity?0:newCapacity+newCapacity/2;if(newCapacity<size()+count)newCapacity=size()+count;
T* fresh=_Alval.allocate(newCapacity);T* out=copy(_Myfirst,where,fresh);out=_Ufill(out,count,copyValue);copy(where,_Mylast,out);count+=size();if(_Myfirst)_Alval.deallocate(_Myfirst,_Myend-_Myfirst);_Myend=fresh+newCapacity;_Mylast=fresh+count;_Myfirst=fresh;
}else if((size_type)(_Mylast-where)<count){T* oldLast=_Mylast;_Ucopy(where,oldLast,where+count);_Ufill(_Mylast,count-(_Mylast-where),copyValue);_Mylast+=count;fill(where,_Mylast-count,copyValue);
}else{T* oldLast=_Mylast;_Mylast=_Ucopy(oldLast-count,oldLast,oldLast);copy_backward(where,oldLast-count,oldLast);fill(where,where+count,copyValue);}}
}
struct PKCStreamRequest;
typedef std::vector<PKCStreamRequest*> Target;
template PKCStreamRequest ** std::vector<PKCStreamRequest *, std::allocator<PKCStreamRequest *> >::_Ufill(PKCStreamRequest **, unsigned int, PKCStreamRequest *const &);
