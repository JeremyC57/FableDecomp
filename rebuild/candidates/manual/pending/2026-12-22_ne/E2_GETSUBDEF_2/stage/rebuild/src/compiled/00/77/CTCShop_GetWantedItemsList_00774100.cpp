// CTCShop::GetWantedItemsList() const -- the def indices of every stocked item whose price multiplier is above the shop def's wanted threshold (an empty list when the thing has no shop def)
// Leaf: ?GetWantedItemsList@CTCShop@@QBE?AV?$vector@JV?$allocator@J@std@@@std@@XZ
// Naming wave 27 (family vl2, DECISIONS_W26 D6): the vector is STLport 4.6 std::vector<long, allocator<long> > (: _Vector_base, the
//   _STLP_alloc_proxy end pointer): the copy ctor 0x00514160 ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z and the protected
//   grow-insert 0x00440990 take their own rows' spellings, and the row its Ego_r / FableWin Leaf. Was CLongVector (CLongVectorBase /
//   CLongAllocProxy, InsertGrow(.., const SScalarTag&, unsigned long, bool)).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00774100, 432 bytes (+ int3 padding), `ret 4` (vector<long> by hidden pointer).
// Callees: CDefClassBase::GetSubDef<CShopDef> 0x005130A0 (landed spelling, CTCShop::GetName 0x00772610); vector<long>
//   copy ctor 0x00514160 (the by-value return: no NRVO in VC7.1); vector<long>::_M_insert_overflow 0x00440990 (push_back
//   growth); free 0x00BFEA14 (the local vector's storage); the defs' virtual slot 1 on release.
// Layout: CThing PDef +0x70 (landed FindDefaultStockItem 0x00772250); CTCShop Stock map<long, CShopItem> +0x34 (PDB +0x3c;
//   retail STLport vectors before it are 12 bytes); CShopDef MinPriceMultiplierForItemToBeWanted +0xa0 (PDB +0xb0: two
//   16-byte PDB maps are 12 bytes in retail); map node key +0x10, CShopItem +0x14 (PriceMultiplier +0x18).
// Shape: the def test is a named bool over two by-value CDefPointer copies of the thing's def (`inc [def+4]` per copy, the
//   conditional-temporary flags in ebx, the bool in a frame byte); the vector is the STLport _Vector_base/_STLP_alloc_proxy
//   structure; the loop inlines push_back and the tree increment. The vector members are the shared STLport bodies, out of line.
// Shared headers (ED2 2026-12-23): CTCShop, CShopDef; GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_WANTED
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopDef.h"
#include "engine/CTCShop.h"
#include "engine/CDefClassBase_GetSubDef.h"
std::vector<long> CTCShop::GetWantedItemsList() const
{
    std::vector<long> wanted;
    CDefPointer<const CShopDef> shopDef;
    bool noShopDef = ParentThing->GetPBaseDef().IsNull() || !ParentThing->GetPBaseDef()->GetSubDef(&shopDef);
    if (noShopDef)
        return wanted;
    for (std::map<long, CShopItem>::const_iterator it = Stock.begin(); it != Stock.end(); ++it)
        if (it->second.PriceMultiplier > shopDef->MinPriceMultiplierForItemToBeWanted)
            wanted.push_back(it->first);
    return wanted;
}
