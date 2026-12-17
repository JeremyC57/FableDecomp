// CTCChest::Persist(CPersistContext*, bool) -- the container contents persisted through CTCContainer's hook, then the "ChestOpen" flag (default false)
// Leaf: ?Persist@CTCChest@@UAEXPAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00750010, length 50 bytes (+ int3 padding). Vtable 0x0126957C
// (CTCChest) slot 1, the TC persist hook.
// Callees: CTCContainer's slot-1 persist @ 0x008ED2B0 (called non-virtually: CTCChest skips
// CTCContainerRewardHero's own hook 0x0074E240; the manifest names it "Persist_TransferContainerContents"),
// CPersistContext::Transfer<bool>(name, value, default) @ 0x004045C0 (folded with Transfer<signed char>).
// Layout: ChestOpen +0x30 (Ego_r.pdb +0x34 less the 4 bytes of the retail CTCContainer vector).
// Shape: the base hook first (both arguments forwarded), then the transfer; its `false` default is a
// one-byte temporary bound to the const reference and homed in the dead second-argument slot
// (`mov byte ptr [esp+1Ch],0`), the member address formed by advancing `this` (`add esi,30h`).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCONTAINER_ONSERIALISE
class CPersistContext { public:
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0
};
#include "engine/CTCContainer.h"

// PLAN5 agent A (2026-12-17; coordinator ruling for 0x008ED2B0, option a, as 0x0074E240): the base is engine/CTCContainer.h on the retail
// CTCBase branch (0x18 bytes) with its opt-in FABLE_RETAIL_CTCCONTAINER_ONSERIALISE; the base hook binds the PDB spelling
// ?OnSerialise@CTCContainer@@MAEXAAVCPersistContext@@_N@Z (was the stand-in ?Persist@CTCContainer_Calls@@). This row's self is unchanged.
struct CTCContainerRewardHero_Calls : CTCContainer {        // retail 0x1c bytes
    bool          Enabled;                                  // +0x18
    bool          CreateObjectsThatTimeOut;                 // +0x19
    unsigned char _pad1a[2];
};

class CTCChest : public CTCContainerRewardHero_Calls { public:            // vtable 0x0126957C
    unsigned char ChestOpener[0x14];                        // +0x1c COpenCloseHelper
    bool          ChestOpen;                                // +0x30
    virtual void Persist(CPersistContext* context, bool flag);
};

void CTCChest::Persist(CPersistContext* context, bool flag)
{
    CTCContainer::OnSerialise(*context, flag);
    context->Transfer("ChestOpen", ChestOpen, false);
}