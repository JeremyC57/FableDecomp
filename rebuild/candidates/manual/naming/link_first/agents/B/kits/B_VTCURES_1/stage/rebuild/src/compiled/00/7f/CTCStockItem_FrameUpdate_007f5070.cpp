// CTCStockItem::FrameUpdate() -- a for-sale item that has a shop but no price-tag primitive yet asks its thing for a frame update, so that the primitive gets created
// Leaf: ?FrameUpdate@CTCStockItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F5070, 37 bytes: push esi ; mov esi,ecx ; call GetShopTC ; test eax,eax ; je R ; mov al,[esi+0Ch] ; test al,al ; je R ;
//   mov eax,[esi+18h] ; test eax,eax ; jne R ; mov ecx,[esi+4] ; pop esi ; jmp CThing::SetAsFrameUpdated ; R: pop esi ; ret
// Name: Ego_r.pdb + FableWin.pdb; slot 9 of the vftable 0x01240C1C (its only reference), FrameUpdate in engine/CTCBase.h. Was ?FrameUpdate@CTCStockItem_Methods@@QAEXXZ.
// Callees: CTCStockItem::GetShopTC() const 0x007F4FC0 (the landed row's self; was a private GetStockHolder), CThing::SetAsFrameUpdated 0x004C7C40 (tail jump).
// Layout: engine/CTCStockItem.h (Ego_r.pdb): ForSale +0x0C, PrimHandle +0x14 (its Data +0x18); ParentThing +0x04 through GetParentThing.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#define FABLE_RETAIL_CTCSTOCKITEM_OVERRIDES
#define FABLE_RETAIL_CTCSTOCKITEM_PRIMHANDLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCStockItem.h"

void CTCStockItem::FrameUpdate()
{
    if (GetShopTC() && ForSale && PrimHandle.IsNull())
        GetParentThing().SetAsFrameUpdated();
}
