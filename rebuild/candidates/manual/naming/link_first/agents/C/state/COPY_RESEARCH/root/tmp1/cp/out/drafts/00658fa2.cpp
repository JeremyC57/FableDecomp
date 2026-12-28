// CTCVillage::GetNextGuardTypeAndIncrement() -- picks the def index of the next respawned guard: the respawn counter (post-incremented) walks the people def's weighted guard respawn table, falling back to the plain guard def
// Leaf: GetNextGuardTypeAndIncrement
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658FA2, 227 bytes (plain `ret`, `leave`): frame-pointer size TU,
// `#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CREATE_VILLAGER_PASS27      // CVillagePeopleDef: the PDB member list and the inline StatGetTypeName
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // homes 0x00485033 / 0x0048550C are size-mode copies
#include "fable_string.h"
#include "engine/CVillagePeopleDef.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase_GetSubDef.h"      // the real GetSubDef<T> body: VC7.1 sees that the out slot does not escape (retail keeps 0x00512FE0 out of line)
#pragma optimize("y", off)
#pragma optimize("s", on)
class CThing { public:
    unsigned char    _pad_0x00[0x70];
    CDefPointer<const CDefClassBase> PDef;      // +0x70 CDefPointer<const CThingBaseDef>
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
        CDefPointer<const CDefClassBase> thingDef(ParentThing->PDef);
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

// Copies: VC7.1 writes the pick-any template copies at the END of the TU, in the optimize mode that holds there. Retail's
// CDefClassBase::GetSubDef<CVillagePeopleDef> (0x00512FE0) is the /O2 body, so the size mode of this row's own code ends here (back to the command line).
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
