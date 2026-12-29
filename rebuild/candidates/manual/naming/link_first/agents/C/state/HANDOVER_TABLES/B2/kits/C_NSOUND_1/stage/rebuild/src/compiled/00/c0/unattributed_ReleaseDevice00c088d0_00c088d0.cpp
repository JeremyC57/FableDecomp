// CSoundSystem::DeleteAtmosSystem() -- under the library's lock, deletes the atmosphere system when there is one
// Leaf: ?DeleteAtmosSystem@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C088D0, 103 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Its two users call it on the sound system: the destructor 0x00C09380 (call 0x00C093EB) and PKCDeferredBank::DeleteMe 0x00C14C30 on its member +0x04. The object at +0x64 is what LHA::CSystem::GetAtmosSystem returns; slot 17 is its destructor.
// Naming (kit C_ATMOS_1, 2026-12-26): the self was ?ReleaseDevice@CInputManagerDX_00c088d0@@QAEXXZ.
#define FABLE_RETAIL_CSOUNDSYSTEM_ATMOS_CLASS
#include "libpk/CSoundAtmos.h"
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

void CSoundSystem::DeleteAtmosSystem()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    if (Atmos) {
        delete Atmos;
        Atmos = 0;
    }
}
