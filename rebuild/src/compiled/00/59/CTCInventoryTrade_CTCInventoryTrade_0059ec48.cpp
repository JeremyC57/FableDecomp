// CTCInventoryTrade::~CTCInventoryTrade() -- delete every UI component the inventory owns and empty the list, then destroy the trade members in reverse order and both bases
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059EC48, length 250 bytes (tail jump into the primary base dtor).
// Vtables: CTCInventoryTrade primary 0x01253034, its NHeroInformationScreens::CBase side 0x0125301C at +0x130 (both stored
// first), the CBase vtable 0x0123A3E0 re-stored by its inline empty dtor before the jump.
// Callees: the Components erase(first, last) @ 0x00485AA7 (catalog "CGuiControlListBox::SelectEntryFromData" is
// propagated), the STLport container dtors (catalog "CActiveFile::OnReadFinished", propagated byte twins): the
// CComponent-to-CComponent maps @ 0x005B21F4, ~CWideString @ 0x0099B510, the CComponent-to-(CWideString, long) maps
// @ 0x005B2847, map<long, long> @ 0x004DD2B1, the CComponent-to-CList maps @ 0x005B2160, the CComponent-to-(long, long) maps
// @ 0x005B211F, list<long> @ 0x0042AB73, vector<CEnginePrimitiveHandle> @ 0x00440C40;
// NInventory::CTCInventoryBase::~CTCInventoryBase @ 0x005C00A0.
// Shape: size-optimised TU (`#pragma optimize("s", on)`, as the landed CTCInventoryClothing dtor 0x005B7049, whose model
// this follows: under speed the loop entry test is `test ; jbe` instead of the sar flags' `je`); the body walks the
// base's Components vector by index (`size()` recomputed each pass, `delete` = null test + virtual scalar deleting dtor
// with 1) and empties it through an inline clear() = erase(begin(), end()) (the vector address is the `this` of the
// call, so the range is pushed straight from [edi+4] / [edi]).
// Layout: Ego_r.pdb CTCInventoryTrade at retail offsets (CTCInventoryBase is 0x130 bytes in retail, containers 12 bytes,
// list 4): TradeAnimPrimitiveHandles +0x134, NotInStock +0x140, ItemsToBuy/ItemsToSell +0x144/+0x150, Sell/Buy/Wanted
// ListsByCategory +0x180/+0x18c/+0x198, SpecialItemsToDelete +0x1a4, NumBuyable/Sellable/WantedThings +0x1b0/+0x1bc/+0x1c8,
// SpecialItemString +0x1fc, ItemBuyLists/ItemSellLists +0x200/+0x20c; the base's Components vector at +0x0c.
// engine/CTCInventoryTrade.h is the flattened PDB layout (16-byte containers), so the class is modelled locally.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0059ec48 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CTCInventoryTrade@@UAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_TRADE_DESTRUCTOR_PASS33
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYTRADE_VSLOTS3
#define FABLE_RETAIL_CTCINVENTORYTRADE_HISCREEN
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_PROCESSTRADEACTION
#define FABLE_RETAIL_CTCINVENTORYTRADE_ADDITEMTOINVENTORY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CTCInventoryTrade.h"
#include "engine/NUISystem_CComponent.h"

#pragma optimize("s", on)
CTCInventoryTrade::~CTCInventoryTrade()
{
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
}
