// CCRCSymbolMap::UpdateDirtyQuick()const -- Sort pending map entries before lookup.
// Leaf: ?UpdateDirtyQuick@CCRCSymbolMap@@QBEXXZ
// Identity: PDB original UpdateDirtyQuick()const; adjacent UpdateDirty00a38fb0 also trims through00a39a00, this quick form only sorts. SLONGMap+4 pair<ulong,long>, own RTTI129cf84 original base chain. Sort009b8520.
// Layout: SLONGMap +0x04 is the shared CVectorMap (vector 12, empty Compare +12, Dirty +13): Update tests Dirty and calls Sort. The members behind it are not modelled.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CVectorMap.h"
class CCRCSymbolMap : public CBaseClassNonCopyable {
public:
    void UpdateDirtyQuick() const;
private:
    mutable CVectorMap<unsigned long, long> SLONGMap;      // +0x04
};

void CCRCSymbolMap::UpdateDirtyQuick() const
{
    SLONGMap.Update();
}
