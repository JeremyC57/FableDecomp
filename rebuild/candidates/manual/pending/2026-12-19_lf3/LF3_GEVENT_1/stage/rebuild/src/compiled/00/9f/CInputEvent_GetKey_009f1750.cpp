// CGameEventPackageSet::GetNoPackages() const -- the package count (+0)
// Leaf: ?GetNoPackages@CGameEventPackageSet@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F1750, 3 bytes: mov eax,[ecx] ; ret
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetNoPackages@CGameEventPackageSet@@QBEKXZ (public const); the shared header declares it
//   (FABLE_RETAIL_CGAMEEVENTPACKAGESET_ACCESSORS, native calls 0x009F1730 / 0x009F1750) and the landed caller 0x0041726D binds this spelling here.
//   Was the shared stand-in ?Get@T@@QAEHXZ (141 rows, a strong duplicate).
#define FABLE_RETAIL_CGAMEEVENTPACKAGESET_ACCESSORS
#include "engine/CGameEventPackageSet.h"

unsigned long CGameEventPackageSet::GetNoPackages() const
{
    return NoPackages;
}
