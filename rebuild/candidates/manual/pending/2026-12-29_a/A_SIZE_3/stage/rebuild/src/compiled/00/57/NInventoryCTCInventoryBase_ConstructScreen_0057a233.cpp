// NInventory::CTCInventoryBase::ConstructScreen(NUISystem::CComponent* parent) -- the base inventory builds no screen: returns null
// Leaf: ?ConstructScreen@CTCInventoryBase@NInventory@@UAEPAVCComponent@NUISystem@@PAV34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A233, 5 bytes: `xor eax,eax ; ret 4` (thiscall, one argument).
// Identity: NInventory::CTCInventoryBase vftable 0x01253DBC slot 77 (+0x134) is this address (the base's own entry; the header's VTABLE
//   list names it ConstructScreen, slot 77). FableWin.pdb ?ConstructScreen@CTCInventoryBase@NInventory@@UAEPAVCComponent@NUISystem@@PAV34@@Z
//   (public virtual; one PDB).
// Respell (agent DEF44, 2026-12-07): from the made-up ?ConstructScreen@CTCInventoryBase@@QAEHH@Z (a local non-virtual int stand-in, global
//   scope) onto engine/NInventory_CTCInventoryBase.h's complete-method model (the 0x005BDCB4 macro set), so the ~CTCInventoryBase 0x005C00A0 vftable's slot 77 binds
//   this self (vtgate2 / vtmi).
// Size mode: 0x0057A233 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
NUISystem::CComponent* CTCInventoryBase::ConstructScreen(NUISystem::CComponent* parent)
{
    return 0;
}
}
