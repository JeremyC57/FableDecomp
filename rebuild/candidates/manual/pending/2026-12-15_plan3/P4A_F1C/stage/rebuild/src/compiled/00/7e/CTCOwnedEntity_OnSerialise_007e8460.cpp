// CTCOwnedEntity::OnSerialise(CPersistContext& context, bool) -- persist the navigation-TC flag, a version number (1) and the owner's UID: saving writes the UID remapped for the save, loading reads it and remaps a non-zero version-1 UID back
// Leaf: ?OnSerialise@CTCOwnedEntity@@MAEXAAVCPersistContext@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E8460, length 297 bytes (+ int3 padding), `ret 8`. FableWin.pdb
// ?OnSerialise@CTCOwnedEntity@@MAEXAAVCPersistContext@@_N@Z.
// Callees: CPersistContext::Transfer<bool> @ 0x004045C0, Transfer<long> @ 0x00410BE0, Transfer<unsigned __int64> @ 0x0044BB00
// (each `(name, value&, const default&)`), CThing::IsLevelLess @ 0x004C7930, CTCBase::GetThingManager @ 0x00686AE0,
// CThingManager::RemapUIDForSerialisation(bool, bool, long, unsigned __int64) @ 0x0051E210 (edx:eax).
// Keys: 0x01270C04 "SwitchableNavigationTCAdded", 0x01266744 "VersionNumber", 0x01270BF8 "OwnerUID".
// Shape: the landed CTCActivationTrigger::OnSerialise (0x0077B0D0) model: the literal defaults bound to the const references
// (ebx zero register; the long default homed in the dead `context` argument slot), separate save / load arms, the save arm
// transferring a remapped copy of OwnerUID (a frame __int64) and the load arm remapping the member in place; the load
// arm's version local is left uninitialised (retail stores nothing before the Transfer).
// Layout: Ego_r.pdb CTCOwnedEntity (0x20): CTCBase {vptr, ParentThing +4, flags +8}, SwitchableNavigationTCAdded +0x0c,
// POwner +0x0d (CIntelligentPointer<CThing>, 8 bytes, unaligned in the PDB too), OwnerUID +0x18; retail CThing level short
// +0x8e; CPersistContext mode +0x18 (1 or 3 = saving).
// F1-H1 (P4A): the class is the shared engine/CTCOwnedEntity.h (protected virtual OnSerialise, the CTCBase slot-1 override) on CTCBase's
// polymorphic retail branch (the header defines FABLE_RETAIL_CTCBASE / FABLE_RETAIL_CINTELLIGENTPOINTER); was a row-local model on CTCBaseLayout.
#include "engine/CTCOwnedEntity.h"
class CThingManager { public:
    unsigned __int64 RemapUIDForSerialisation(bool saving, bool levelLess, unsigned long level, unsigned __int64 uid) const;   // 0x0051E210 (Ego_r / FableWin ?RemapUIDForSerialisation@CThingManager@@QBE_K_N0K_K@Z)
};
class CPersistContext { public:
    unsigned char _pad00[0x18];
    long Mode;                                  // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: bool 0x004045C0; long 0x00410BE0; unsigned __int64 0x0044BB00
};

void CTCOwnedEntity::OnSerialise(CPersistContext& context, bool)
{
    context.Transfer("SwitchableNavigationTCAdded", SwitchableNavigationTCAdded, false);
    if (context.IsSaving()) {
        long version = 1;
        context.Transfer("VersionNumber", version, 0L);
        unsigned __int64 uid = GetThingManager().RemapUIDForSerialisation(true, ParentThing->IsLevelLess(), ParentThing->GetCurrentMapNumber(), OwnerUID);
        context.Transfer<unsigned __int64>("OwnerUID", uid, 0);
    } else {
        long version;
        context.Transfer("VersionNumber", version, 0L);
        context.Transfer<unsigned __int64>("OwnerUID", OwnerUID, 0);
        if (version == 1 && OwnerUID != 0)
            OwnerUID = GetThingManager().RemapUIDForSerialisation(false, ParentThing->IsLevelLess(), ParentThing->GetCurrentMapNumber(), OwnerUID);
    }
}