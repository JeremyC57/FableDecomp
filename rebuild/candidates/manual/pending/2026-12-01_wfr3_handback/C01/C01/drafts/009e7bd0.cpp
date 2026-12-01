#pragma optimize("t", on)
// Leaf: ?CSymbolMap_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// wfr3 C01 (u16): the +0x04 member (CSymbolMap::SLONGMap, a CVectorMap whose storage is the STLport
//   std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo> >) is destroyed by that vector's destructor, called out of line
//   (FableWin.pdb ??1?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@...@std@@QAE@XZ, the landed 0x006FCF10 self;
//   FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE, declaration only), where a free __fastcall stand-in DestructSecondMember_006fcf10 named it.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CSYMBOLMAP
#include "engine/CSymbolMap.h"
extern void __fastcall DestructFirstMember_004ad4a0(void* member);
extern void __fastcall CSymbolMap_Destruct(void* map);
typedef std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo> > CSymbolInfoVector;
void* __fastcall CSymbolMap_CompositeScalarDeletingDestructor(void* map, int, unsigned int flags)
{
    DestructFirstMember_004ad4a0(static_cast<unsigned char*>(map) + 20);
    reinterpret_cast<CSymbolInfoVector*>(static_cast<unsigned char*>(map) + 4)->CSymbolInfoVector::~vector();
    CSymbolMap_Destruct(map);
    if (flags & 1)
        operator delete(map);
    return map;
}
