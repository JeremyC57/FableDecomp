#pragma optimize("s", on)
// CTCInventory::ProcessButtonYReleased() -- in item selection, Y toggles quick-access assign mode (off when on; on when the remove mode is off); then the base handling
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581B01, length 47 bytes.
// Callees: CTCInventory::SetQuickAccessAssign(bool) 0x00581A14, NInventory::CTCInventoryBase::
//          ProcessButtonYReleased() 0x005BC692 (tail jump).
// Vtable slot 61 of CTCInventory (0x01250DE4). Ego_r PDB: ?ProcessButtonYReleased@CTCInventory@@UAEXXZ.
// Retail layout (engine/CTCInventory.h is the wider PDB layout): InventorySelectionState +0x1c,
// EnableQuickAccessAssign +0x1cc, EnableQuickAccessRemove +0x1cd.
// Shape: /Os cross-jumping merges the two SetQuickAccessAssign calls behind their different pushes
// (`push eax` = false / `push 1`) and the byte tests compare against the zeroed eax.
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
    bool EnableQuickAccessAssign;                    // +0x1cc (PDB +0x204)
    bool EnableQuickAccessRemove;                    // +0x1cd (PDB +0x205)
    void SetQuickAccessAssign(bool assign);          // 0x00581A14
    void ProcessButtonYReleased();
};

void CTCInventory::ProcessButtonYReleased()
{
    if (InventorySelectionState == 1) {
        if (EnableQuickAccessAssign)
            SetQuickAccessAssign(false);
        else if (!EnableQuickAccessRemove)
            SetQuickAccessAssign(true);
    }
    NInventory::CTCInventoryBase::ProcessButtonYReleased();
}