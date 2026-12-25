#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#include "engine/CSymbolMap.h"
#pragma optimize("t", on)
extern void __fastcall DestructFirstMember_004ad4a0(void* member);

extern void __fastcall CSymbolMap_Destruct(void* map);
template <> std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo>, std::allocator<std::pair<CCharString, CSymbolMap::CSymbolInfo> > >::~vector();  // 0x006FCF10
void* __fastcall CSymbolMap_CompositeScalarDeletingDestructor(void* map, int, unsigned int flags)
{
    DestructFirstMember_004ad4a0(static_cast<unsigned char*>(map) + 20);
    ((std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo>, std::allocator<std::pair<CCharString, CSymbolMap::CSymbolInfo> > >*)(static_cast<unsigned char*>(map) + 4))->~vector();
    CSymbolMap_Destruct(map);
    if (flags & 1)
        operator delete(map);
    return map;
}
