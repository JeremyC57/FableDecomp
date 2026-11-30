// CTCStockItem::OnInitialActivate() -- the item stays for sale only while it still has a shop
// Leaf: ?OnInitialActivate@CTCStockItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F5050: push esi; mov esi,ecx; call 0x7f4fc0; test eax,eax; je L; mov al,[esi+0xc];
// test al,al; jne R; L: mov byte[esi+0xc],0; R: ret
// Identity: CTCStockItem vtable 0x01240C1C slot 6 (rtti-vtables-full: this address in that one slot only), the
// CTCBase::OnInitialActivate override; Ego_r.pdb / FableWin.pdb ?OnInitialActivate@CTCStockItem@@UAEXXZ.
// Callee: CTCStockItem::GetShopTC() const @ 0x007F4FC0 (Ego_r.pdb / FableWin.pdb ?GetShopTC@CTCStockItem@@QBEPAVCTCShop@@XZ, the landed
// row's self), out of line.
// Shape (HP31, 2026-11-30): the retail polymorphic class (FABLE_RETAIL_CTCSTOCKITEM, CTCBase base) with the HP31 declarations;
// engine/CTCStockItem.h (Ego_r.pdb): ForSale +0x0c.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#include "engine/CTCStockItem.h"

void CTCStockItem::OnInitialActivate()
{
    if (GetShopTC() == 0 || ForSale == 0)
        ForSale = 0;
}
