// CTCHeroRememberCrimes::`scalar deleting destructor'(unsigned int) -- the implicit destructor (the map at +0x0C, then ~CTCBase), then free the object on flag bit 0
// Leaf: ?CTCHeroRememberCrimes_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00756CC0.
// Callees: ~map 0x00756AB0 (RegionNamesToCrimeDurationAndFine, map<CCharString, pair<long, long> >, Ego_r.pdb), ~CTCBase 0x00686830, operator delete 0x00BFE9BC.
#pragma optimize("t", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY              // ~map 0x00756AB0 stays a call
#include "engine/CTCBase.h"
#include "stlport/fable_map.h"

void* __fastcall CTCHeroRememberCrimes_CompositeScalarDeletingDestructor(void* crimes, int, unsigned int flags)
{
    typedef std::map<CCharString, std::pair<long, long> > TRegionNameToFineMap;
    reinterpret_cast<TRegionNameToFineMap*>(static_cast<unsigned char*>(crimes) + 12)->TRegionNameToFineMap::~TRegionNameToFineMap();
    static_cast<CTCBase*>(crimes)->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(crimes);
    return crimes;
}
