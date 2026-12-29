// CTCInventoryWeapons::ProcessButtonBReleased() -- the weapons screen's override: forwards to NInventory::CTCInventoryBase::ProcessButtonBReleased (0x005BC66F), compiled as a tail call
// Leaf: ?ProcessButtonBReleased@CTCInventoryWeapons@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2E63, 5 bytes (`jmp rel32` to 0x005BC66F). Virtual slot 59 of the CTCInventoryWeapons vtable 0x01253FF4
// (rebuild/manifest/rtti-vtables.tsv); the base body 0x005BC66F is slot 59 of the CTCInventoryBase vtables.
// Names (PLAN6 producer P3): Ego_r.pdb / FableWin.pdb ?ProcessButtonBReleased@CTCInventoryWeapons@@UAEXXZ; the callee binds the base member's PDB spelling. Was a free extern "C"
//   forwarder to the placeholder ForwardTarget_005bc66f.
// Size mode: 0x005C2E63 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_INVENTORY_WEAPONS_LIFETIME_PASS33
#include "engine/ETCInterfaceType.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCInventoryWeapons.h"

void CTCInventoryWeapons::ProcessButtonBReleased()
{
    NInventory::CTCInventoryBase::ProcessButtonBReleased();
}
