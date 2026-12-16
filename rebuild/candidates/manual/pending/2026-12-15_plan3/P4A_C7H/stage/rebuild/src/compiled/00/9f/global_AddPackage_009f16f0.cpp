// CGameEventPackageSet::AddPackage(const CGameEventPackage* package) -- append one package (0x648 bytes) at NoPackages and count it
// Leaf: ?AddPackage@CGameEventPackageSet@@QAEXPBVCGameEventPackage@@@Z
// Naming (P4A_C7H, R11 tier B + caller match 0x004AEAA0): the Ego_r + FableWin spelling, declared through the guarded add-only opt-in
//   FABLE_RETAIL_CGAMEEVENTPACKAGESET_ADDPACKAGE of engine/CGameEventPackageSet.h; was the stand-in ?AddPackage@CGameEventPackageSet_Methods@@QAEXPBVCGameEventPackage@@@Z.
#define FABLE_RETAIL_CGAMEEVENTPACKAGESET_ADDPACKAGE
#include "engine/CGameEventPackageSet.h"  // retyped onto the PDB layout; byte parity re-verified
struct CGameEventPackageOverlay {
    unsigned long Unknown0x00;
    unsigned long EventCount;
    unsigned char RawEvents[0x640];
};

struct CGameEventPackageSetOverlay {
    unsigned long NoPackages;
    CGameEventPackageOverlay Packages[50];
};

class CGameEventPackage;

extern "C" void* memcpy(void*, const void*, unsigned int);

void CGameEventPackageSet::AddPackage(const CGameEventPackage* package)
{
    CGameEventPackageSetOverlay* const set = reinterpret_cast<CGameEventPackageSetOverlay*>(this);
    unsigned char* destination =
        reinterpret_cast<unsigned char*>(this) + set->NoPackages * 0x648 + 0x4;

    memcpy(destination, package, 0x192 * 4);

    set->NoPackages = set->NoPackages + 1;
}