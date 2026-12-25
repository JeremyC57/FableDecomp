// public: virtual void __thiscall NInventory::CTCInventoryBase::CloseInventory(void)
// Leaf: ?CloseInventory@CTCInventoryBase@NInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BD597.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s", on)
// NInventory::CTCInventoryBase::CloseInventory() -- clears InventoryOpen, notifies the global GUI owner, walks the categories (an inlined empty per-category hook) and resets the two animation def indices
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BD597, length 68 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: the global object at 0x013B8790 (method @ 0x004374B0, manifest "CPlayerGui::Open", propagated). CTCInventoryBase virtual slot 31 (vtable 0x01253DBC); the manifest label "CCategory::SetQuestPersistentFlagForItems" is propagated and rejected.
// Retail CTCInventoryBase: the PDB layout minus 4 bytes per vector before each member -- Categories
// (vector<CCategory>, 0x2C-byte elements) at +0x20, InventoryOpen at +0x58 (PDB +0x60),
// InventoryAnimThingDefIndex at +0x124 and RHSetInvItemDefIndex at +0x128 (PDB +0x138/+0x13C).
// The category loop survives with an empty body: size() is re-read every iteration.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_OPEN
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::CloseInventory()
{
    InventoryOpen = false;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().Open();
    for (unsigned long i = 0; i < Categories.size(); ++i) { }   // the per-category step is empty in the shipped build; retail keeps the loop
    InventoryAnimThingDefIndex = 0;
    RHSetInvItemDefIndex = 0;
}
