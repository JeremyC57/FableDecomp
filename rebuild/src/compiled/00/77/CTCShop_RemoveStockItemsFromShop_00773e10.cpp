// Leaf: ?RemoveStockItemsFromShop@CTCShop@@QAEXXZ
// CTCShop::RemoveStockItemsFromShop() -- kill every alive owned object of the shop thing that is a stock item, then set the stock state to 1
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00773E10, 202 bytes (plain `ret`).
// Callees: the interface LowerBound @ 0x0040F020, CBaseIntelligentPointer::GetPItem const @ 0x00A01B50 (four times per
// object), CDefClassBase::GetSubDef_0059350c(CDefPointer&) @ 0x0059350C (the 'CStockItemDef' instantiation; landed spelling),
// CThing::Kill(bool) @ 0x004C9B80, CTCShop::SetStockState(ESTOCK_STATE) @ 0x00773C00; the stock def's virtual slot 1 (destroy).
// Layout: CThing interface bitset +0x20 (0x21 = bit 1 of the second word, `test byte ptr [+24h],2`), map +0x44, dead flag
// bit 0 of +0x91, PDef +0x70; the interface 0x21 component is CTCThingOwner (Ego_r.pdb: ObjectList at +0x0c, a retail
// 4-byte STLport list -- the header node pointer -- of CIntelligentPointer<CThing>, node {next, prev, item at +8}).
// Shape: HasTC then the one-ternary GetTC into a named owner (kept in ebp); the stock def out pointer is zeroed through the
// zero register and released only on the alive path (its scope is the inner block); the thing's def is fetched into a local
// before the out pointer is pushed.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCShop.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCShop::RemoveStockItemsFromShop()
{
    CTCThingOwner* tc_thing_owner;
    if (ParentThing->GetTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = objects.begin(); it != objects.end(); ++it) {
            CDefPointer<const CStockItemDef> stock_def;
            if (IS_THING_ALIVE(*it) && (*it)->PeekBaseDef().GetSubDef(&stock_def))
                (*it)->Kill(true);
        }
    }
    SetStockState(STOCKED_NO);
}
