// CCodaPlayback::SetVolume(CPanel* panel, float volume) -- under the audio module lock, scale a non-3D source's volume by the panel's master volume and hand it to CODA
// Leaf: ?SetVolume@CCodaPlayback@@UAEXPAUCPanel@@M@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27620, 75 bytes (`ret 8`, no EH frame). Descriptive names (no PDB or RTTI
//   covers the libpk audio library; the strings after the vtable read "CODA reports source is NOT playing"): the
//   manifest's "CEngineSubPrimitive_AllocateBuffer" is propagated. The function is slot 1 of vtable 0x012B4034.
// Callees: PKCProtectionInstance @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 over the module lock 0x0143BAFC,
//   CODA_SourceSetGain @ 0x00C35AF0 (`__stdcall`, `ret 8`).
// Shape: no EH frame although the lock has a destructor: the only call inside the lock is an `extern "C"` CODA
//   function, which /EHsc assumes cannot throw. The scaled volume is stored back into the argument slot.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"          // the CODA C API (__stdcall; nothrow under /EHsc)

extern PKCCriticalSection g_soundLock;             // 0x0143BAFC the audio library's module lock

void CCodaPlayback::SetVolume(CPanel* panel, float volume)
{
    PKCProtectionInstance lock(&g_soundLock);
    if (!m_b3D)
        volume *= panel->m_masterVolume;
    CODA_SourceSetGain(m_pSource, volume);
}