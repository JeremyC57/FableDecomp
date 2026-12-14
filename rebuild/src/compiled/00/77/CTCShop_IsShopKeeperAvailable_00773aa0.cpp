// CTCShop::IsShopKeeperAvailable() const -- TRUE when the shop is open (StockState 0), its keeper is alive, has the CTCShopKeeper component (interface 0x90) and that component's RepressedOpinions flag is set
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe 0x00773AA0, 118 bytes (plain `ret`, BOOL result).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// @ 0x0040F020 (inline GetInterface, landed CAIStateGroupBase::CleanupMain 0x008FD050 form).
// Layout: retail CTCShop: StockState +0x0C, PShopKeeper (CIntelligentPointer<CThingCreatureBase>) +0x10; CThing
// presence bitset +0x20 (type 0x90 = bit 16 of +0x30), interface map +0x44, dead flag +0x91 bit 0; retail
// CTCShopKeeper (PDB less the 4 bytes of the debug vector): RepressedOpinions +0x42 (PDB 0x46).
// Shape: IS_THING_ALIVE inlined, the presence test on a third GetPItem, the type key in the `push ecx` slot.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00605ce0/respell/00773aa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsShopKeeperAvailable@CTCShop@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_AVAILABLE
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#include "engine/CThingCreatureBase.h"
#include "engine/CTCShop.h"
#include "engine/CTCShopKeeper.h"
#include "engine/ThingAlive.h"

bool CTCShop::IsShopKeeperAvailable() const
{
    CTCShopKeeper* shopKeeper;
    return StockState == STOCKED_YES && IS_THING_ALIVE(PShopKeeper) &&
           PShopKeeper->GetTC(&shopKeeper) && shopKeeper->GetRepressedOpinions();
}
