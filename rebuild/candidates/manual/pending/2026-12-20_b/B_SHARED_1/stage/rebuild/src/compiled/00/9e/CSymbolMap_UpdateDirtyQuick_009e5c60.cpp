// CSymbolMap::UpdateDirtyQuick()const -- Sort pending map entries before lookup.
// Leaf: ?UpdateDirtyQuick@CSymbolMap@@QBEXXZ
// Identity: CSymbolMap::UpdateDirtyQuick()const (chunk 695): this body only sorts, as the landed CCRCSymbolMap::UpdateDirtyQuick 0x00A38FE0 does, and FableWin orders UpdateDirty (0x009E5C30, sort + trim) before UpdateDirtyQuick, as retail does; caller TransferIn 0x009E2590; original nested CSymbolInfo GroupName/EntryName/Val gives16-byte pair. Own RTTI129c158 -> CBaseClassNonCopyable -> CBaseClass. Sort009e7e40.
// Layout: SLONGMap +0x04 is the shared CVectorMap (vector 12, empty Compare +12, Dirty +13): Update tests Dirty and calls Sort. The members behind it are not modelled.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CBaseClassNonCopyable.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
template <class V> class CCompareString { };
class CSymbolMap : public CBaseClassNonCopyable {
public:
    class CSymbolInfo {
    public:
        CCharString GroupName;
        CCharString EntryName;
        long Val;
    };
    void UpdateDirtyQuick() const;
private:
    mutable CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> > SLONGMap;   // +0x04
};

void CSymbolMap::UpdateDirtyQuick() const
{
    SLONGMap.Update();
}
