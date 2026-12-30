#ifndef FABLE_STLPORT_VECTOR_COUNTED_COMPONENT_SPEED_H
#define FABLE_STLPORT_VECTOR_COUNTED_COMPONENT_SPEED_H
// Fidelity: scaffolding, not retail. The members of std::vector<CCountedPointer<NUISystem::CComponent> > that a size-built unit calls are speed code
// in Fable.exe: ~vector 0x00535900, _M_insert_overflow 0x005359D0, push_back 0x00535AD0, with __destroy_aux 0x00535420, __uninitialized_copy
// 0x00534760 and __uninitialized_fill_n 0x005347A0. A template member takes the optimize setting at the end of its unit, so a unit under
// optimize("s") writes other bytes. Explicit specializations take the setting at their own line; the text is the STLport text of
// stlport/fable_containers.h, word for word. The bodies stay in sight: declared only, the calling rows 0x005B76D1 / 0x005B8743 come out other. Plain inline is enough: VC7.1 calls them.
// Needs FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_STLP_OUTOFLINE_UNINIT_FILL_N and FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL.
// Include it after the other STLport and engine headers; it ends with optimize("", on), a size pragma of the unit stands below it.
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NUISystem { class CComponent; }
#ifdef _MSC_VER
#define FABLE_COUNTED_COMPONENT_FASTCALL __fastcall
#pragma optimize("ty", on)
#else
#define FABLE_COUNTED_COMPONENT_FASTCALL
#endif
namespace std {
typedef CCountedPointer<NUISystem::CComponent> FableCountedComponent;
template<> inline void FABLE_COUNTED_COMPONENT_FASTCALL __destroy_aux(FableCountedComponent* first,FableCountedComponent* last,const __false_type&) {
    for(;first!=last;++first) _Destroy(&*first);
}
template<> inline FableCountedComponent* FABLE_COUNTED_COMPONENT_FASTCALL __uninitialized_copy(FableCountedComponent* first,FableCountedComponent* last,FableCountedComponent* result,const __false_type&) {
    FableCountedComponent* cur=result;for(;first!=last;++first,++cur) _Construct(&*cur,*first);return cur;
}
template<> inline FableCountedComponent* FABLE_COUNTED_COMPONENT_FASTCALL __uninitialized_fill_n(FableCountedComponent* first,unsigned int n,const FableCountedComponent& x,const __false_type&) {
    FableCountedComponent* cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur;
}
template<> inline void vector<FableCountedComponent>::_M_insert_overflow(iterator position,const FableCountedComponent& x,const __false_type&,size_type fillLength,bool atEnd) {
    const size_type oldSize=size();const size_type len=oldSize+(max)(oldSize,fillLength);
    FableCountedComponent* newStart=this->_M_end_of_storage.allocate(len);FableCountedComponent* newFinish=newStart;
    newFinish=__uninitialized_copy(this->_M_start,position,newStart,__false_type());
    if(fillLength==1) {_Construct(newFinish,x);++newFinish;}
    else newFinish=__uninitialized_fill_n(newFinish,fillLength,x,__false_type());
    if(!atEnd) newFinish=__uninitialized_copy(position,this->_M_finish,newFinish,__false_type());
    _M_clear();_M_set(newStart,newFinish,newStart+len);
}
template<> inline void vector<FableCountedComponent>::push_back(const FableCountedComponent& x) {
    if(this->_M_finish!=this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish,x);
        ++this->_M_finish;
    } else _M_insert_overflow(this->_M_finish,x,_IsPODType(),1,true);
}
template<> inline vector<FableCountedComponent>::~vector() { _Destroy(this->_M_start,this->_M_finish); }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#ifdef FABLE_RETAIL_STLP_SUIT_PART_FILL_N_SIZE_BODY
// Opt-in (rows 0x005B76D1 and 0x005B8743): __uninitialized_fill_n for EClothingSuitPart, size code, plain inline: vector<EClothingSuitPart>::_M_insert_overflow
// 0x005BB4E6 expands it, while FABLE_STLP_OUTOFLINE_UNINIT_FILL_N keeps the general one out of line for the other vectors of the two screens.
#include "engine/EClothingSuitPart.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline EClothingSuitPart* FABLE_FASTCALL __uninitialized_fill_n(EClothingSuitPart* first,unsigned int n,const EClothingSuitPart& x,const __false_type&) {
    EClothingSuitPart* cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur;
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
#undef FABLE_COUNTED_COMPONENT_FASTCALL
#endif
