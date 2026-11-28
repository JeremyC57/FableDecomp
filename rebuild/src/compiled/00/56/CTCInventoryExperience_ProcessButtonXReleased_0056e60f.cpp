// CTCInventoryExperience::ProcessButtonXReleased() -- base handler, then clear the "remove" spend event flags
// Retail 0x0056E60F, 30 bytes (vtable 0x0124F108 slot 60; the manifest label ProcessButtonAReleased is propagated from slot 58 -- the name here follows the slot order 54 AHeld, 56 XHeld, 58 AReleased, 59 BReleased, 60 = this). Calls the base
// the base slot-60 handler (0x005BC68F, a non-virtual qualified call),
// then, when the screen is in its spending state (InventorySelectionState == 1, +0x1C), clears both flag bytes of the
// ExperienceSpendRemove event (+0x1D0 enable, +0x1D1 initiate).
// Layout: the PDB header (engine/CTCInventoryExperience.h) puts ExperienceSpendAdd at +0x20C; retail
// is 0x44 bytes narrower (12-byte STLport vectors/maps), so this file uses a local retail-offset model.
// Size-optimised module (/Os): the two zero byte stores are immediates, not a shared `xor al,al`.
// Leaf: ProcessButtonXReleased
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
    void ProcessButtonXReleased();
};

void CTCInventoryExperience::ProcessButtonXReleased()
{
    NInventory::CTCInventoryBase::ProcessButtonXReleased();
    if (InventorySelectionState == 1) {
        ExperienceSpendRemove.enable = false;
        ExperienceSpendRemove.initiate = false;
    }
}