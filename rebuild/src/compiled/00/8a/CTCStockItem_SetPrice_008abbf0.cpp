// CTCStockItem::SetPrice(long price) -- store the new price and release the item's price-tag primitive (it is rebuilt on the next draw)
// Leaf: ?SetPrice@CTCStockItem@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABBF0, length 67 bytes (`ret 4`).
// Callees: the primitive's virtual slots 3 (+0x0C, the last-handle notification, with the handle) and 1 (+0x04, Destroy
// when the count reaches zero).
// Layout: engine/CTCStockItem.h (Ego_r.pdb, 0x1c bytes): Price +0x10, PrimHandle (CEnginePrimitiveHandle: vptr 0x0122F598 +
// CIVCountedPointer<CEnginePersistentPrimitiveBase> Data) +0x14, with FABLE_RETAIL_CTCSTOCKITEM_PRIMHANDLE.
// Shape: the handle's inline Clear() (`if (Data.IsUnique()) Data->OnLastHandleReleased(this); Data = 0;`, the
// CIVCountedPointer `operator=(0)` = release + a second unconditional zero store) on a handle reference held in esi.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSTOCKITEM_PRIMHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCSTOCKITEM_SETPRICE_DECL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCStockItem.h"

void CTCStockItem::SetPrice(long price)
{
    Price = price;
    PrimHandle.Clear();
}
