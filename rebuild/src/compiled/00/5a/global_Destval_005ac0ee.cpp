// CTCInventoryTrade::OpenActualSellInventoryPC() -- rebuild the PC trade screen as the hero's sell list: drop the current components,
// then build the sell inventory
// Leaf: ?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AC0EE, 16 bytes, thiscall; the size-optimised trade TU (unaligned entry, as its twin
//   OpenActualWantedInventoryPC 0x005AC0FE): `push esi ; mov esi,ecx ; call DeleteComponents ; mov ecx,esi ; pop esi ; jmp <construct>`.
// Name: Ego_r.pdb 0x0061BCA4 S_GPROC32 CTCInventoryTrade::OpenActualSellInventoryPC (16 bytes, beside OpenActualWantedInventoryPC)
//   + FableWin.pdb 0x02330ADF ?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ; its one caller CWorld::EAOpenPCSellTradingMenu
//   0x0062C840 already binds this spelling. Was the stand-in ?Dest_val@@YIXPAX@Z (catalog _global::Dtor_ConstructActualSellInventoryPCBase).
// Callees: ?DeleteComponents@CTCInventoryTrade@@QAEXXZ 0x0059C8AE (Ego_r.pdb, public; engine/CTCInventoryTrade.h _CLOSEINVENTORY) and
//   ?ConstructActualSellInventoryPC@CTCInventoryTrade@@AAEXXZ 0x005A4CDD (Ego_r.pdb + FableWin.pdb, private; _PCINVENTORY; the
//   landed row's Leaf).
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_PCINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALSELLINVENTORYPC
#include "engine/CTCInventoryTrade.h"
#pragma optimize("s", on)

void CTCInventoryTrade::OpenActualSellInventoryPC()
{
    DeleteComponents();
    ConstructActualSellInventoryPC();
}
