// class CDataMarkerOutput::CElement * __fastcall std::__uninitialized_fill_n<class CDataMarkerOutput::CElement *, unsigned int, class CDataMarkerOutput::CElement>(class CDataMarkerOutput::CElement *, un
// Leaf: ??$__uninitialized_fill_n@PAVCElement@CDataMarkerOutput@@IV12@@std@@YIPAVCElement@CDataMarkerOutput@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD4EA0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x00CDBDC0 (CDataMarkerOutput::CElement>>::_M_insert_overflow) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_fill_n@PAVCMarkerDataEntry@@IV1@@std@@YIPAVCMarkerDataEntry@@PAV1@IABV1@ABU__false_type@0@@....
// Model: the caller 0x00CDBDC0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
#include "fable_compiler.h"
#include <new>
#include <stdlib.h>
#ifndef _MSC_VER
#define __fastcall
#define __forceinline inline
#define __declspec(x)
#endif
namespace std {
struct __false_type {__false_type(){}};
template<class T>class allocator{};
template<class V,class T,class A>class _STLP_alloc_proxy:public A {public:V _M_data;};
template<class T,class A>class _Vector_base {public:T* _M_start;T* _M_finish;_STLP_alloc_proxy<T*,T,A> _M_end_of_storage;};
template<class T,class U>FABLE_FORCEINLINE void _Construct(T* p,const U& value){new(p)T(value);}
template<class Input,class Output>__declspec(noinline) Output __fastcall __uninitialized_copy(Input first,Input last,Output result,const __false_type&){for(;first!=last;++first,++result)_Construct(result,*first);return result;}
template<class Iter,class Size,class T>__declspec(noinline) Iter __fastcall __uninitialized_fill_n(Iter first,Size count,const T& value,const __false_type&){for(;count>0;--count,++first)_Construct(first,value);return first;}
template<class T>FABLE_FORCEINLINE const T& max(const T& a,const T& b){return a<b?b:a;}
template<class T,class A=allocator<T> >class vector:public _Vector_base<T,A> {public:
__declspec(noinline) void _M_insert_overflow(T* position,const T& value,const __false_type&,unsigned int count,bool atEnd){
const unsigned int oldSize=this->_M_finish-this->_M_start;const unsigned int length=oldSize+max(oldSize,count);
T* start=length?(T*)malloc(length*sizeof(T)):0;
T* finish=__uninitialized_copy(this->_M_start,position,start,__false_type());
if(count==1){new(finish)T(value);++finish;}else finish=__uninitialized_fill_n(finish,count,value,__false_type());
if(!atEnd)finish=__uninitialized_copy(position,this->_M_finish,finish,__false_type());
_M_clear();
this->_M_finish=finish;this->_M_start=start;this->_M_end_of_storage._M_data=start+length;
}
void push_back(const T& value){if(this->_M_finish!=this->_M_end_of_storage._M_data){new(this->_M_finish)T(value);++this->_M_finish;}else _M_insert_overflow(this->_M_finish,value,__false_type(),1,true);}
protected:__declspec(noinline) void _M_clear(){T* last=this->_M_finish;for(T* p=this->_M_start;p!=last;++p)p->~T();if(this->_M_start)free(this->_M_start);}
};
}
class CCharStringData;
class CCharString{public:CCharStringData* PStringData;CCharString();CCharString(const CCharString&);~CCharString();};
class CDataMarkerOutput{public:class CElement{public:CCharString VariableName,DataAsString;unsigned long DataAsULONG;};};
typedef CDataMarkerOutput::CElement Element;

template CDataMarkerOutput::CElement * __fastcall std::__uninitialized_fill_n<CDataMarkerOutput::CElement *, unsigned int, CDataMarkerOutput::CElement>(CDataMarkerOutput::CElement *, unsigned int, CDataMarkerOutput::CElement const &, std::__false_type const &);
