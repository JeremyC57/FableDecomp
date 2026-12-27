// NInventory::CTCInventoryBase::CloseInventory() -- clears InventoryOpen, notifies the GUI owner, walks the categories (an inlined empty per-category hook) and resets the two animation def indices
// Leaf: ?CloseInventory@CTCInventoryBase@NInventory@@UAEXXZ
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BD597, length 68 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Name: Ego_r.pdb and FableWin.pdb (public virtual); slot 31 of the vtable 0x01253DBC.
// Callees: CPlayerGui::Open @ 0x004374B0 on CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass (0x013B8790), read through the inline static accessor Get().
// Members: Categories +0x20, InventoryOpen +0x58, InventoryAnimThingDefIndex +0x124, RHSetInvItemDefIndex +0x128.
// The category loop survives with an empty body (CCategory::OnInventoryClose): size() is re-read every iteration.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ONINVENTORYCLOSE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_OPEN
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CPlayerGui.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

namespace NInventory {

void CTCInventoryBase::CloseInventory()
{
    InventoryOpen = false;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Open();
    for (unsigned long i = 0; i < Categories.size(); ++i)
        Categories[i].OnInventoryClose();
    InventoryAnimThingDefIndex = 0;
    RHSetInvItemDefIndex = 0;
}

}
