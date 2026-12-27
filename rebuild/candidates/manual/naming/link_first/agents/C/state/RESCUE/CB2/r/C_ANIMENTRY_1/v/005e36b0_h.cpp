// void std::vector<std::pair<unsigned long, CAnimationEntry>, std::allocator<std::pair<unsigned long, CAnimationEntry>>>::push_back(std::pair<unsigned long, CAnimationEntry> const &) -- STLport vector push_back of a CRC-keyed animation entry: copy-construct at the end when there is room, else grow through _M_insert_overflow
//   Was the stand-in label: vector<pair<unsigned long, CAnimationEntry> >::push_back(const pair<unsigned long, CAnimationEntry>& x) -- STLport vector push_back of a CRC-keyed animation entry: cop...
// Leaf: ?push_back@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXABU?$pair@KVCAnimationEntry@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E36B0, 83 bytes, `ret 4` (__fastcall).
// Callees: 0x005E31F0 _M_insert_overflow(pos, x, __false_type(), 1, true) (landed as CTargetPointVectorReserveAndCopy).
// Callers: 0x005DD346 (CAnimationSet) and 0x005E38FD.
// Label: catalogued as `std_Vector_PushBack_Inline`.
// TU: VC7.1 emits ?push_back@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXABU?$pair@KVCAnimationEntry@@@2@@Z as a pick-any COMDAT in the landed row 0x005E38C0 (CVectorMapunsignedlongCAnimationEntryCKeyPairCompareLessunsignedlongCAnimationEn_Insert_005e38c0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
// 005e38c0 CVectorMap::Insert
// Leaf: ?Insert@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXABKABVCAnimationEntry@@@Z
// Flags:
#include <new>
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CIVCountedPointeeBase.h"
template<class T>class CIVCountedPointer {
private:CIVCountedPointeeBase*Object;
public:CIVCountedPointer():Object(0){}
 FABLE_FORCEINLINE CIVCountedPointer(const CIVCountedPointer&p):Object(p.Object){if(Object)Object->AddRef();}
 ~CIVCountedPointer(){Release();}
 void Release(){CIVCountedPointeeBase*p=Object;if(p){if(p->Release()==0)p->Delete();Object=0;}}
};
class CDefString{private:long TablePos;};
class CAnimComponentMap;
class CAnimationEntry{public:long BankIndex;CDefString AnimName,GroupName;
 FABLE_FORCEINLINE CAnimationEntry(const CAnimationEntry&v):BankIndex(v.BankIndex),AnimName(v.AnimName),GroupName(v.GroupName),Components(v.Components){}
private:CIVCountedPointer<CAnimComponentMap>Components;};
namespace std{
template<class A,class B>struct pair{A first;B second;pair(const A&a,const B&b):first(a),second(b){}FABLE_FORCEINLINE pair(const pair&p):first(p.first),second(p.second){}};
template<class T>class allocator{};
template<class V,class T,class A>class _STLP_alloc_proxy:public A{public:V _M_data;};
template<class T,class A>class _Vector_base{protected:T*_M_start;T*_M_finish;_STLP_alloc_proxy<T*,T,A>_M_end_of_storage;};
struct __false_type;
template<class T,class A=allocator<T> >class vector:public _Vector_base<T,A>{public:void push_back(const T&);protected:void _M_insert_overflow(T*,const T&,const __false_type&,unsigned int,bool);};
}
template<class T>class CArray:public std::vector<T>{};
template<class K,class V>class CKeyPairCompareLess{};
extern "C" void* __cdecl malloc(unsigned int);
extern "C" void __cdecl free(void*);
// The body of the home 0x005E31F0, visible so that the compiler sees that the overflow path does not keep the value reference: this object emits an
// equal pick-any copy of it. The empty tags are homed on the atEnd slot, as in the home.
namespace std{
struct __false_type{};
template<class I,class F>F __fastcall __uninitialized_copy(I,I,F,const __false_type&);                 // 0x005E16F0
template<class F,class S,class T>__declspec(noinline)F __fastcall __uninitialized_fill_n(F first,S n,const T&x,const __false_type&){ // 0x005E1740, equal copy
 F cur=first;
 for(;n>0;--n,++cur)if(cur)new(cur)T(x);
 return cur;
}
template<class F>void __fastcall __destroy_aux(F,F,const __false_type&);                                // 0x00454404
FABLE_FORCEINLINE const unsigned&max(const unsigned&a,const unsigned&b){return a<b?b:a;}
template<class T,class A>__declspec(noinline)void vector<T,A>::_M_insert_overflow(T*pos,const T&value,const __false_type&,unsigned n,bool atEnd){
 const __false_type&tag=(const __false_type&)atEnd;
 unsigned old=this->_M_finish-this->_M_start;unsigned capacity=old+max(old,n);
 T*buffer=capacity?(T*)malloc(capacity*sizeof(T)):0;
 T*finish=__uninitialized_copy(this->_M_start,pos,buffer,tag);
 if(n==1){if(finish)new(finish)T(value);++finish;}
 else finish=__uninitialized_fill_n(finish,n,value,tag);
 if(!atEnd)finish=__uninitialized_copy(pos,this->_M_finish,finish,tag);
 __destroy_aux(this->_M_start,this->_M_finish,tag);if(this->_M_start)free(this->_M_start);
 this->_M_start=buffer;this->_M_finish=finish;this->_M_end_of_storage._M_data=buffer+capacity;
}
}
namespace std{
template<class T,class A>__declspec(noinline)void vector<T,A>::push_back(const T&x){
 if(this->_M_finish!=this->_M_end_of_storage._M_data){new(this->_M_finish)T(x);++this->_M_finish;}
 else _M_insert_overflow(this->_M_finish,x,__false_type(),1,true);
}
}
// Layout: original public CArray base shrinks16 donor bytes to12 retail; Compare12 and Dirty13.
template<class K,class V,class C>class CVectorMap:public CArray<std::pair<K,V> >{
private:C Compare;bool Dirty;
public:typedef std::pair<K,V>value_type;
 void Insert(const K&key,const V&value){this->push_back(value_type(key,value));Dirty=true;}
};
template void CVectorMap<unsigned long,CAnimationEntry,CKeyPairCompareLess<unsigned long,CAnimationEntry> >::Insert(const unsigned long&,const CAnimationEntry&);
