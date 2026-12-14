//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Byte-exact reconstruction of CTCInventory::SetHighlightedItemAsQuickAccessItem @ 0x005850df
//   cc=__fastcall ret=void params=CTCInventory*, long
//   Modeled as a real C++ member so VC7.1 emits __fastcall (this in ecx, long on stack).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005850df (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetHighlightedItemAsQuickAccessItem@CTCInventory@@QAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_ASSIGNTHINGPC
#define FABLE_RETAIL_INVENTORY_HIGHLIGHT_PASS33
#include "engine/CTCInventory.h"

#pragma optimize("s", on)
void CTCInventory::SetHighlightedItemAsQuickAccessItem(long slot)
{
    const long thingIndex = GetHighlightedItem();
    if (thingIndex)
        SetThingAsQuickAccessItem(thingIndex, slot, false);
}
