// CTCVillage::GetNextGuardTypeAndIncrement() -- picks the def index of the next respawned guard: the respawn counter (post-incremented) walks the people def's weighted guard respawn table, falling back to the plain guard def
// Leaf: ?GetNextGuardTypeAndIncrement@CTCVillage@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658FA2, 227 bytes (plain `ret`, `leave`): frame-pointer size TU,
// `#pragma optimize("y", off)` + `#pragma optimize("s", on)` (`and [ebp-4],0` zero store). Ego_r.pdb
// `?GetNextGuardTypeAndIncrement@CTCVillage@@QAEJXZ`.
// Callees: CDefClassBase::GetSubDef<CVillagePeopleDef> 0x00512FE0 (the shared body of engine/CDefClassBase_GetSubDef.h) on a copied counted
//          pointer to the parent thing's def (+0x70); the defs' slot 1 on the last release.
// Layout: retail CTCVillage (every list 4 bytes, see the landed IsHeroCriminal 0x0065BFCE): ParentThing +0x04,
//         NextGuardRespawn +0xa4 (PDB +0x130); retail CVillagePeopleDef: Guard +0x94, GuardRespawnType +0xa8,
//         GuardRespawnQuantity +0xb4 (PDB +0xb8; one 12-byte vector before it).
// Shape: the thing's def pointer is copied into a local counted pointer (add-ref, then the null-tested short release
//        after the lookup; the out pointer's zero store comes first); the quantity walk subtracts each entry from the
//        respawn index and returns the matching type when it goes negative or at the last entry (`js` / `je`, the loop
//        bound re-read through size()); the fallback `def->Guard` dereferences unconditionally, so the final release
//        has no null test and both returns share it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

class CThing { public:
    unsigned char             _pad_0x00[0x70];
    CDefPointer<CDefClassBase> PDef;            // +0x70
};
class CTCVillage { public:
    void*         __vftable;                    // +0x00
    CThing*       ParentThing;                  // +0x04 (CTCBase)
    unsigned char _pad_0x08[0x9c];
    long          NextGuardRespawn;             // +0xa4
    long GetNextGuardTypeAndIncrement();
};

long CTCVillage::GetNextGuardTypeAndIncrement()
{
    long respawn = NextGuardRespawn++;
    CDefPointer<const CVillagePeopleDef> def;
    {
        CDefPointer<CDefClassBase> thingDef(ParentThing->PDef);
        thingDef->GetSubDef(&def);
    }
    if (!def.IsNull() && def->GuardRespawnType.size() != 0 && def->GuardRespawnType.size() == def->GuardRespawnQuantity.size()) {
        for (unsigned int i = 0; i < def->GuardRespawnQuantity.size(); ++i) {
            respawn -= def->GuardRespawnQuantity[i];
            if (respawn < 0 || i == def->GuardRespawnQuantity.size() - 1)
                return def->GuardRespawnType[i];
        }
    }
    return def->Guard;
}

// VC7.1 compiles the template copies of a file in the mode that holds at its end. The function above is size-mode code; the home of the copy of GetSubDef<CVillagePeopleDef>
// 0x00512FE0 is in the command line's mode.
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
