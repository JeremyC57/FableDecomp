// CTCStockItem::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) -- the component draws nothing: ignores the prepare info
// Leaf: ?DrawPreparePrimitivesForRendering@CTCStockItem@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F4E70, 3 bytes, thiscall: `ret 4`.
// Identity: slot 11 of CTCStockItem's vtable 0x01240C1C (rebuild/manifest/rtti-vtables.tsv; the only reference), the CTCBase slot 11
//   DrawPreparePrimitivesForRendering override (engine/CTCBase.h); Ego_r.pdb + FableWin.pdb name sets
//   ?DrawPreparePrimitivesForRendering@CTCStockItem@@UAEXABVCEnginePrimitivePrepareInfo@@@Z.
// Model: engine/CTCStockItem.h (retail branch) with the add-only declaration opt-in FABLE_RETAIL_CTCSTOCKITEM_DRAWPREPARE (this kit).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_DRAWPREPARE
#include "engine/CTCStockItem.h"

void CTCStockItem::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&)
{
}
