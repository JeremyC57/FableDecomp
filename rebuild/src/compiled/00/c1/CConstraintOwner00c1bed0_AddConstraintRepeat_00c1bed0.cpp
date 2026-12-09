// CAudioResources::SetHeadroomBits(unsigned int) -- under the profile lock at 0x0143BAFC, hands the headroom bits to the platform setter (@ 0x00C336F0); `this` is not used
// Leaf: ?SetHeadroomBits@CAudioResources@@QAEXI@Z
// Name (run ares, R-NFB20-2 (b) / F-NFB20-1, 2026-12-09; was the made-up ?Add@CTarget_00c10b30@@QAEXPAX@Z): the only caller is
//   CSoundEventManager::SetHeadroomBits 0x00C10B30 (LHA::CEngine slot 0, R-NFB20-1), which calls this on its +0x7BC CAudioResources with the
//   bits; 0x00C336F0 passes them to the platform singleton 0x0143BB5C's +0x1D4 object and the mixer (+0x58, +0x1C). Descriptive name by
//   position in the headroom chain (basis `style`, DESCRIPTIVE_NAMES); libpk has no PDB or RTTI.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Vendor naming wave V1 (one address, one name): 0x00C336F0 ?AudioSystem_SetListenerTarget@@YGXPAX@Z (was ?NotifyGlobalManager_00c336f0@@YGXPAX@Z)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1BED0, 41 bytes (`ret 4`).
// Callees: PKCProtectionInstance::PKCProtectionInstance(void*) @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (the 8-byte scoped lock),
//   the `__stdcall` setter @ 0x00C336F0 (landed spelling kept, a pointer parameter; the bits pass through a cast, same bytes; F-NFB20-1).
// Shape: `sub esp,8` frame for the lock, the argument re-read from its slot after the lock constructor, no
//   `add esp` after the `__stdcall` call.
#define FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"

extern PKCCriticalSection g_soundLock;   // 0x0143BAFC
void __stdcall AudioSystem_SetListenerTarget(void* constraint);   // 0x00C336F0

void CAudioResources::SetHeadroomBits(unsigned int bits)
{
    PKCProtectionInstance lock(&g_soundLock);
    AudioSystem_SetListenerTarget(reinterpret_cast<void*>(bits));
}
