#pragma optimize("s", on)
// CTCInventory::ProcessInventoryInputRight() -- leaves quick-access assign and remove modes, then runs the base class's right-input handling
// Leaf: ProcessInventoryInputRight
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581A54, length 25 bytes.
// Callees: CTCInventory::SetQuickAccessAssign(bool) 0x00581A14, NInventory::CTCInventoryBase::
//          ProcessInventoryInputRight() 0x005BC649 (tail jump).
// Vtable slot 41 of CTCInventory (0x01250DE4; the base vtable 0x01253DBC holds 0x005BC649 there);
// Ego_r PDB: ?ProcessInventoryInputRight@CTCInventory@@UAEXXZ follows ProcessInventoryInputLeft.
// Retail layout (engine/CTCInventory.h is the wider PDB layout): EnableQuickAccessRemove +0x1cd.
// Shape: SetQuickAccessAssign stays a call (out of line in this /Os TU, three callers), the
// one-store SetQuickAccessRemove is inlined (`mov byte ptr [esi+1CDh],0`), and the qualified base
// call is a sibling `jmp`.
// NF482 class port (2026-11-28): the base is the shared NInventory::CTCInventoryBase (engine/NInventory_CTCInventoryBase.h: retail
// layout, sizeof 0x130 asserted; its _VTABLE opt-in declares the class's virtuals in retail slot order, Ego_r / FableWin spellings),
// replacing this row's global-scope stand-in model; the qualified base call now binds the PDB spelling, and the override is virtual
// (the Ego_r / FableWin U spelling of the self). CTCInventory stays the row's local retail-offset model, from +0x130.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"

class CTCInventory : public NInventory::CTCInventoryBase { public:
    unsigned char _pad_0x130[0x1cc - 0x130];
    bool EnableQuickAccessAssign;              // +0x1cc (PDB +0x204)
    bool EnableQuickAccessRemove;              // +0x1cd (PDB +0x205)
    void SetQuickAccessAssign(bool assign);    // 0x00581A14
    void SetQuickAccessRemove(bool remove) { EnableQuickAccessRemove = remove; }
    void ProcessInventoryInputRight();
};

void CTCInventory::ProcessInventoryInputRight()
{
    SetQuickAccessAssign(false);
    SetQuickAccessRemove(false);
    NInventory::CTCInventoryBase::ProcessInventoryInputRight();
}