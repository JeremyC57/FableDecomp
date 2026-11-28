// CTCInventoryExperience::ProcessButtonAReleased() -- base handler, then clear the "add" spend event flags
// Retail 0x0056E5EC, 30 bytes (vtable 0x0124F108 slot 58). Calls the base
// NInventory::CTCInventoryBase::ProcessButtonAReleased (0x005BC65C, a non-virtual qualified call),
// then, when the screen is in its spending state (InventorySelectionState == 1, +0x1C), clears both flag bytes of the
// ExperienceSpendAdd event (+0x1C8 enable, +0x1C9 initiate).
// Layout: the PDB header (engine/CTCInventoryExperience.h) puts ExperienceSpendAdd at +0x20C; retail
// is 0x44 bytes narrower (12-byte STLport vectors/maps), so this file uses a local retail-offset model.
// Size-optimised module (/Os): the two zero byte stores are immediates, not a shared `xor al,al`.
#pragma optimize("s", on)
struct ExperienceSpendEvent {
    bool enable;              // +0x00
    bool initiate;           // +0x01
    unsigned char _pad[2];
    long time;            // +0x04
};

// NF482 class port (2026-11-28): the base is the shared NInventory::CTCInventoryBase (engine/NInventory_CTCInventoryBase.h: retail
// layout, sizeof 0x130 asserted; its _VTABLE opt-in declares the class's virtuals in retail slot order, Ego_r / FableWin spellings),
// replacing this row's global-scope stand-in model; the qualified base call now binds the PDB spelling, and the override is virtual
// (the Ego_r / FableWin U spelling of the self). CTCInventoryExperience stays the row's local retail-offset model, from +0x130.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NInventory_CTCInventoryBase.h"

class CTCInventoryExperience : public NInventory::CTCInventoryBase { public:
    unsigned char _pad_0x130[0x1c8 - 0x130];
    ExperienceSpendEvent ExperienceSpendAdd;    // +0x1C8
    ExperienceSpendEvent ExperienceSpendRemove; // +0x1D0
    void ProcessButtonAReleased();
};

void CTCInventoryExperience::ProcessButtonAReleased()
{
    NInventory::CTCInventoryBase::ProcessButtonAReleased();
    if (InventorySelectionState == 1) {
        ExperienceSpendAdd.enable = false;
        ExperienceSpendAdd.initiate = false;
    }
}