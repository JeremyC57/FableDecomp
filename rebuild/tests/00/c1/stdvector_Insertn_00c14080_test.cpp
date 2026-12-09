#include "fable_compiler.h"
#include <stdio.h>
// std::vector::_Insert_n(iterator,unsigned int,const value_type&) -- Original Dinkumware pointer insertion, growth and alias-safe temporary.
// Leaf: ?_Insert_n@?$vector@PAUPKCStreamRequest@@V?$allocator@PAUPKCStreamRequest@@@std@@@std@@QAEXPAPAUPKCStreamRequest@@IABQAU3@@Z
// Identity: descriptive. Own worker-queue destructor00c14560 inserts null quit request into member24, whose actual allocator/first/last/end offsets0/4/8/12 prove Dinkumware vector16. Own _Xlen00c13840,_Ucopy00c13ec0,_Ufill00c13fc0,fill00c13a80,copy_backward00c13d40. Original library pointer pointee type not recovered, distinct descriptive incomplete classes prevent conflating helper addresses. Actual scalar new00bfea1a/scalar delete00bfe9bc, imported memmove01440144; 1.5 capacity growth and max elements0x3fffffff.
// Layout: genuine vector with allocator member then three pointers; helpers use actual copy/fill semantics.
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
struct _Scalar_ptr_iterator_tag{};template<class _BidIt1,class _BidIt2>inline _BidIt2 _Copy_backward(_BidIt1 _First,_BidIt1 _Last,_BidIt2 _Dest,_Scalar_ptr_iterator_tag){int _Off=_Last-_First;return ((_BidIt2)memmove(&*_Dest-_Off,&*_First,_Off*sizeof(*_First)));}template<class _BidIt1,class _BidIt2>NOINLINE _BidIt2 __fastcall copy_backward(_BidIt1 _First,_BidIt1 _Last,_BidIt2 _Dest){return (_Copy_backward(_First,_Last,_Dest,_Scalar_ptr_iterator_tag()));}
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
struct PKCStreamRequest;typedef std::vector<PKCStreamRequest*> Target;template void Target::_Insert_n(PKCStreamRequest**,unsigned int,PKCStreamRequest* const&);
struct PKCStreamRequest{public:int tag;};namespace std{template<class T,class A>void vector<T,A>::_Xlen(){throw 7;}}
static bool Case(unsigned int size,unsigned int capacity,unsigned int at,unsigned int count,bool alias){PKCStreamRequest values[10];for(int i=0;i<10;++i)values[i].tag=i;Target t;t._Myfirst=capacity?t._Alval.allocate(capacity):0;t._Mylast=t._Myfirst? t._Myfirst+size:0;t._Myend=t._Myfirst?t._Myfirst+capacity:0;for(unsigned int i=0;i<size;++i)t._Myfirst[i]=values+i;PKCStreamRequest* value=values+9;PKCStreamRequest* expected=alias?t._Myfirst[size-1]:value;t._Insert_n(t._Myfirst?t._Myfirst+at:0,count,alias?t._Myfirst[size-1]:value);bool ok=t.size()==size+count&&t.capacity()>=t.size();for(unsigned int i=0;i<at;++i)ok=ok&&t._Myfirst[i]==values+i;for(unsigned int i=at;i<at+count;++i)ok=ok&&t._Myfirst[i]==expected;for(unsigned int i=at+count;i<size+count;++i)ok=ok&&t._Myfirst[i]==values+i-count;if(t._Myfirst)t._Alval.deallocate(t._Myfirst,t.capacity());return ok;}
int main(){bool ok=Case(0,0,0,3,false)&&Case(5,5,2,4,true)&&Case(5,12,4,3,true)&&Case(5,12,1,2,true)&&Case(5,12,5,2,false)&&Case(5,5,2,0,true);Target t;t._Myfirst=t._Myend=t._Mylast=0;PKCStreamRequest* p=0;bool caught=false;try{t._Insert_n(0,0xffffffffU,p);}catch(int v){caught=v==7;}ok=ok&&caught;puts(ok?"00c14080_TEST PASS":"00c14080_TEST FAIL");return ok?0:1;}