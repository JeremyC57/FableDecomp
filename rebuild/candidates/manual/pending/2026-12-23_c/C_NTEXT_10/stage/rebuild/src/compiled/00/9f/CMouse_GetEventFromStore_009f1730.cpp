// CGameEventPackageSet::GetPackage(unsigned long index) const -- the address of package `index`
// Leaf: ?GetPackage@CGameEventPackageSet@@QBEPBVCGameEventPackage@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F1730. No callees.
// Layout: NoPackages +0x00, the packages from +0x04, sizeof(CGameEventPackage) = 0x648 (the multiplier of the index).
#define FABLE_RETAIL_CGAMEEVENTPACKAGE
#define FABLE_RETAIL_CGAMEEVENTPACKAGESET_ACCESSORS
#include "engine/CGameEventPackage.h"
#include "engine/CGameEventPackageSet.h"

const CGameEventPackage* CGameEventPackageSet::GetPackage(unsigned long index) const
{
    return (const CGameEventPackage*)Packages + index;
}
