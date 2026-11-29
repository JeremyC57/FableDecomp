// CTCDRumble::FrameUpdate() -- count the life timer down and kill the parent thing once it has run out
// Leaf: FrameUpdate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F1890, length 24 bytes.
// Callees: CThing::Kill(bool) @ 0x004C9B80.
// CTCDRumble vtable 0x012408BC slot 9 (rtti-vtables.tsv; chunk label "CTCDRumble::vfunc_9"); slot 9 of the
// CTCBase-derived vtables is FrameUpdate in 93 classes of the manifest.
// PDB CTCDRumble (0x20 bytes): PDef +0x0c, Strength +0x10, Length +0x14, GlobalRumble +0x18, LifeTimer +0x1c.
// Shape: the OLD timer value is tested (`test eax,eax` before the `lea edx,[eax-1]` store, then `jge`):
// a post-decrement compared with zero. Kill takes a stack argument the caller does not have, so
// the call stays `call ; ret` (no sibling jump).
#include "engine/CThing.h"

// NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
// define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDRumble stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCDriverBase.h"

class CTCDRumble : public CTCDriverBase  { public:
    void*         PDef;                                     // +0x0c CDefPointer<const CRumbleDef>
    float         Strength;                                 // +0x10
    float         Length;                                   // +0x14
    bool          GlobalRumble;                             // +0x18
    long          LifeTimer;                                // +0x1c
    void FrameUpdate();
};

void CTCDRumble::FrameUpdate()
{
    if (LifeTimer-- < 0)
        ParentThing->Kill(true);
}