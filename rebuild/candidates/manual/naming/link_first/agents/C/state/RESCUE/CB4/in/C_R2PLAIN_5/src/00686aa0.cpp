// CTCBase::Serialise(CPersistContext& context, bool arg) -- in the save modes (1 and 3) transfer only when the component asks to be saved (virtual slot 23); then forward to the virtual transfer hook (slot 1)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00686AA0, length 50 bytes (+ int3 padding).
// Leaf: ?Serialise@CTCBase@@QAEXAAVCPersistContext@@_N@Z
// Callees: virtual slot 23 (+0x5c; CTCBase's own implementation @ 0x00686970 returns false) and
// virtual slot 1 (+0x04; CTCBase's own implementation @ 0x00686960 is an empty `ret 8`), both on this.
// Callers: the thing persist code @ 0x004C8782 / 0x004CA86E (a non-virtual wrapper).
// Layout: CPersistContext (Ego_r.pdb, 44 bytes) Mode at +0x18 (EMode). engine/CTCBase.h holds the
// layout only (its vptr is a plain word), so the virtual calls go through a local polymorphic model
// `CTCBase_Calls` (as the landed 0x007AEE10 / 0x007B2720); slot names are descriptive.
// Shape: `mode == 1 || mode == 3` with the mode loaded once; the slot-23 test and the forward share
// the exit, the `&&` folds into one `if` around the forward.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#include "engine/CTCBase.h"
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long          Mode;                                   // +0x18
};

void CTCBase::Serialise(CPersistContext& context, bool saving)
{
    long mode = context.Mode;
    if ((mode == 1 || mode == 3) && !IsComponentSerialisable())
        return;
    OnSerialise(context, saving);
}
