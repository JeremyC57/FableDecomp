// CTCContainerRewardHero::Persist(CPersistContext*, bool) -- when the flag is set the "RewardEnabled" flag (default true) is persisted, then CTCContainer's hook persists the contents
// Leaf: ?Persist@CTCContainerRewardHero@@UAEXPAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074E240, length 58 bytes (+ int3 padding). Vtable 0x01269424
// (CTCContainerRewardHero) slot 1, the TC persist hook; the manifest calls it OnSerialise.
// Callees: CPersistContext::Transfer<bool>(name, value, default) @ 0x004045C0 (folded with
// Transfer<signed char>), CTCContainer's slot-1 persist @ 0x008ED2B0 (called non-virtually).
// Layout: Enabled +0x18 (Ego_r.pdb +0x1c less the 4 bytes of the retail CTCContainer vector).
// Shape: the flag is held in ebx across the conditional transfer; the `true` default is a one-byte
// temporary bound to the const reference and homed in the flag's own argument slot
// (`mov byte ptr [esp+20h],1`) although the flag is still live in ebx; the base hook comes last.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCONTAINER_ONSERIALISE
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0
};
#include "engine/CTCContainer.h"

// PLAN5 agent A (2026-12-17; coordinator ruling for 0x008ED2B0, option a): the base is engine/CTCContainer.h on the retail CTCBase branch
// (CTCBase 0xc + the 12-byte STLport vector = 0x18, so Enabled sits at +0x18) with its opt-in FABLE_RETAIL_CTCCONTAINER_ONSERIALISE; the base
// hook binds the PDB spelling ?OnSerialise@CTCContainer@@MAEXAAVCPersistContext@@_N@Z (was the stand-in ?Persist@CTCContainer_Calls@@).
// This row's own self is unchanged (its naming is lane C's record).
class CTCContainerRewardHero : public CTCContainer { public:        // vtable 0x01269424
    bool Enabled;                                           // +0x18
    bool CreateObjectsThatTimeOut;                          // +0x19
    virtual void Persist(CPersistContext* context, bool flag);
};

void CTCContainerRewardHero::Persist(CPersistContext* context, bool flag)
{
    if (flag)
        context->Transfer("RewardEnabled", Enabled, true);
    CTCContainer::OnSerialise(*context, flag);
}