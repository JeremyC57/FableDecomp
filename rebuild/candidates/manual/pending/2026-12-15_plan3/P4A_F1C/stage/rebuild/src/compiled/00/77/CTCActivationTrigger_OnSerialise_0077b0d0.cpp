// CTCActivationTrigger::OnSerialise(CPersistContext& context, bool) -- persist the receptor's thing UID: saving takes it from the linked receptor (0 when none) and remaps it for the save; loading remaps a non-zero saved UID back
// Leaf: ?OnSerialise@CTCActivationTrigger@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077B0D0, length 232 bytes (+ int3 padding), `ret 8`.
// Callees: CThing::IsLevelLess @ 0x004C7930, CTCBase::GetThingManager @ 0x00686AE0 (`mov eax,[0x013B8A1C] ; ret`),
// CThingManager::RemapUIDForSerialisation(bool, bool, long, unsigned __int64) @ 0x0051E210 (edx:eax result),
// CPersistContext::Transfer(const char*, unsigned __int64&, const unsigned __int64&) @ 0x0044BB00 (manifest
// "Transfer<signed_char>", a folded label); the name literal "ReceptorUID" @ 0x0126ACB0.
// Layout = Ego_r.pdb CTCActivationTrigger (32 bytes): CTCBase {vptr, ParentThing +4, flags +8}, PTCReceptor +0x0C,
// ReceptorUID +0x10, Activated +0x18; the receptor's ParentThing (+4) carries the thing UID at +0x18; retail CThing level
// short +0x8E; CPersistContext mode at +0x18 (1 or 3 = saving).
// The engine header CTCBase (vptr word, ParentThing, flags) is the base.
// Shape: the save and load arms each have their own Transfer (the default is a `0` literal bound to the const reference,
// zeroed after the pushes); the zero register ebx serves the null UID, the default and the load-arm `> 0` test (unsigned
// 64-bit: `ja`/`jbe`); the UID is assigned from the receptor first, then remapped in place.
// F1-H1 (P4A): the class is the shared engine/CTCActivationTrigger.h (FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32) with its guarded
// OnSerialise opt-in (protected virtual, the CTCBase slot-1 override; Ego_r.pdb + FableWin.pdb
// ?OnSerialise@CTCActivationTrigger@@MAEXAAVCPersistContext@@_N@Z), on CTCBase's polymorphic retail branch; was a row-local model on CTCBaseLayout.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#define FABLE_RETAIL_CTCACTIVATIONTRIGGER_ONSERIALISE
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCActivationTrigger.h"
class CThingManager { public:
    unsigned __int64 RemapUIDForSerialisation(bool saving, bool levelLess, unsigned long level, unsigned __int64 uid) const;   // 0x0051E210 (Ego_r / FableWin ?RemapUIDForSerialisation@CThingManager@@QBE_K_N0K_K@Z)
};
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                  // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: unsigned __int64 0x0044BB00
};
class CTCActivationReceptorBase {
public:
    virtual void v00();
    CThing* ParentThing;                        // +0x04
};

void CTCActivationTrigger::OnSerialise(CPersistContext& context, bool)
{
    if (context.IsSaving()) {
        if (PTCReceptor == 0) {
            ReceptorUID = 0;
        } else {
            ReceptorUID = PTCReceptor->ParentThing->GetUniqueID();
            ReceptorUID = GetThingManager().RemapUIDForSerialisation(true, ParentThing->IsLevelLess(), ParentThing->GetCurrentMapNumber(), ReceptorUID);
        }
        context.Transfer<unsigned __int64>("ReceptorUID", ReceptorUID, 0);
    } else {
        context.Transfer<unsigned __int64>("ReceptorUID", ReceptorUID, 0);
        if (ReceptorUID > 0)
            ReceptorUID = GetThingManager().RemapUIDForSerialisation(false, ParentThing->IsLevelLess(), ParentThing->GetCurrentMapNumber(), ReceptorUID);
    }
}