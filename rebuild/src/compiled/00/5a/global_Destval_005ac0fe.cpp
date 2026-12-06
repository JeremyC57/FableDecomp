// CTCInventoryTrade::OpenActualWantedInventoryPC() -- rebuild the PC trade screen as the shop's wanted-items list: drop the current
// components, then build the wanted inventory
// Leaf: ?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AC0FE, 16 bytes, thiscall; the size-optimised trade TU (unaligned entry, as its sibling
//   OpenActualBuyInventoryPC 0x005AE972): `push esi ; mov esi,ecx ; call DeleteComponents ; mov ecx,esi ; pop esi ; jmp <construct>`.
// Name: Ego_r.pdb S_GPROC32 CTCInventoryTrade::OpenActualWantedInventoryPC (16 bytes, the same two-call body) + FableWin.pdb 0x02330AFE
//   ?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ; its one caller CWorld::EAOpenPCWantedTradingMenu 0x0062C890 (both PDBs)
//   reaches it on the hero's CTCInventoryTrade (TC 0x17), as the landed EAOpenPCBuyTradingMenu 0x0062C7F0 reaches
//   OpenActualBuyInventoryPC 0x005AE972. Was the stand-in ?Dest_val@@YIXPAX@Z (catalog _global::Dtor_ConstructActualWantedInventoryBase).
// Callees: ?DeleteComponents@CTCInventoryTrade@@QAEXXZ 0x0059C8AE (Ego_r.pdb, public; engine/CTCInventoryTrade.h _CLOSEINVENTORY) and
//   ?ConstructActualWantedInventoryPC@CTCInventoryTrade@@AAEXXZ 0x005A5B31 (Ego_r.pdb + FableWin.pdb, private; _PCINVENTORY; the
//   landed row's Leaf).
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_PCINVENTORY
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALWANTEDINVENTORYPC
#include "engine/CTCInventoryTrade.h"
#pragma optimize("s", on)

void CTCInventoryTrade::OpenActualWantedInventoryPC()
{
    DeleteComponents();
    ConstructActualWantedInventoryPC();
}
