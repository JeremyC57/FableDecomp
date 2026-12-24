// std::vector::resize(unsigned int n, const T& value) -- Resize a counted-pointer vector with explicit destruction on shrink.
// Leaf: ?resize@?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@QAEXIABV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Identity: Own copy0071fa60 and destroy005b26e9 prove CDefPointer<const CThingBaseDef>; creature-generator callers00767200/007673c0.
// Layout: original pointer wrapper is4bytes; STLport vector is12bytes.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __fastcall
#define __forceinline inline
#endif
class CThingBaseDef;class CParticleSimulation;class CEngineSceneGrid;class CCPPointerInfo;
template<class T>class CDefPointer{public:T* Object;~CDefPointer();};
#include "engine/CCountedPointer.h"
namespace std {
struct __false_type{__false_type(){}};
struct input_iterator_tag{};struct forward_iterator_tag:input_iterator_tag{};struct bidirectional_iterator_tag:forward_iterator_tag{};struct random_access_iterator_tag:bidirectional_iterator_tag{random_access_iterator_tag(){}};
template<class Input,class Output,class Distance>Output __fastcall __copy(Input,Input,Output,const random_access_iterator_tag&,Distance*);
template<class Iter>void __fastcall __destroy_aux(Iter,Iter,const __false_type&);
template<class T>class allocator{};
template<class V,class T,class A>class _STLP_alloc_proxy:public A{public:V _M_data;};
template<class T,class A=allocator<T> >class vector {
public:T* _M_start;T* _M_finish;_STLP_alloc_proxy<T*,T,A> _M_end_of_storage;
    unsigned int size()const{return (unsigned int)(_M_finish-_M_start);}
    FABLE_FORCEINLINE T* erase(T* first,T* last){T* result=__copy(last,_M_finish,first,random_access_iterator_tag(),(int*)0);__destroy_aux(result,_M_finish,__false_type());_M_finish=result;return first;}
    void resize(unsigned int n,const T& value){if(n<size())erase(_M_start+n,_M_finish);else _M_fill_insert(_M_finish,n-size(),value);}
public: void _M_fill_insert(CDefPointer<CThingBaseDef const>*, unsigned int, CDefPointer<CThingBaseDef const> const&); protected:
};
}
typedef CDefPointer<const CThingBaseDef> Element;
template void std::vector<Element>::resize(unsigned int,const Element&);