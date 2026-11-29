#ifndef FABLE_ENGINE_CNAVIGATIONPOSITION_H
#define FABLE_ENGINE_CNAVIGATIONPOSITION_H
// CNavigationPosition (new header, chunk 736): Ego_r.pdb Position +0 (C2DVector), Layer +8; sizeof 0xC (CNavQuadTree::RegionSeeds
// walk in 0x00A7A0A0: `push [edi+8] ; push edi ; call GetNodeAt ; add edi,0Ch`).
#include "engine/C2DVector.h"
class CNavigationPosition {
public:
    C2DVector Position;                                                  // +0x0
    long      Layer;                                                     // +0x8
#ifdef FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
    // Nested opt-in (chunk 853, row 0x0050A650): FableWin.pdb ??0CNavigationPosition@@QAE@XZ and ??0CNavigationPosition@@QAE@ABVC2DVector@@J@Z
    // (inline in Ego_r and retail; the copy ??0..@ABV0@@Z is compiler-generated per the PDB method attributes). No layout change.
    CNavigationPosition() { }
    CNavigationPosition(const C2DVector& position, long layer) : Position(position), Layer(layer) { }
#endif
};
#ifdef FABLE_RETAIL_NAV_NATIVE_POSITION_GROWTH_PASS31
#include "stlport/fable_containers.h"
namespace std {
// Inline-budget: 00517ba0 expands the prefix copy, then calls the suffix copy at 00517c81.
template<> FABLE_FORCEINLINE CNavigationPosition* FABLE_FASTCALL __uninitialized_copy(CNavigationPosition* first,CNavigationPosition* last,CNavigationPosition* result,const __false_type&) {
    CNavigationPosition* current=result;
    for (;first!=last;++first,++current) _Construct(&*current,*first);
    return current;
}
// Inline-budget: both the single-element and repeated-element construction loops expand in 00517ba0.
template<> FABLE_FORCEINLINE CNavigationPosition* FABLE_FASTCALL __uninitialized_fill_n(CNavigationPosition* first,unsigned int n,const CNavigationPosition& x,const __false_type&) {
    CNavigationPosition* current=first;
    for(;n>0;--n,++current) _Construct(&*current,x);
    return current;
}
template<> inline void vector<CNavigationPosition>::_M_insert_overflow(iterator position,const CNavigationPosition& x,const __false_type&,size_type fillLength,bool atEnd) {
    const size_type oldSize=size();const size_type len=oldSize+(max)(oldSize,fillLength);
    CNavigationPosition* newStart=this->_M_end_of_storage.allocate(len);CNavigationPosition* newFinish=newStart;
    newFinish=__uninitialized_copy(this->_M_start,position,newStart,__false_type());
    if(fillLength==1) {_Construct(newFinish,x);++newFinish;}
    else newFinish=__uninitialized_fill_n(newFinish,fillLength,x,__false_type());
    if (!atEnd) {
        __false_type tag;
#ifdef _MSC_VER
// Inline-budget: the suffix reaches the original range-copy owner at 00510fe0.
#pragma inline_depth(0)
#endif
        newFinish=__uninitialized_copy(position,this->_M_finish,newFinish,tag);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    _M_clear();_M_set(newStart,newFinish,newStart+len);
}
}
#endif
#endif // FABLE_ENGINE_CNAVIGATIONPOSITION_H
