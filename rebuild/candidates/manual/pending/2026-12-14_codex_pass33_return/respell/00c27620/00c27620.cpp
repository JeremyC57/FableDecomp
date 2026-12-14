// Leaf: ?SetVolume@CCodaPlayback@@UAEXPAUCPanel@@M@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: Playback table 012B4034 slot 1. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
extern "C" void __stdcall CODA_SetSourceVolume(CHANDLE, float);
void CCodaPlayback::SetVolume(CPanel* panel, float volume)
{
    PKCProtectionInstance lock(&g_soundLock);
    if (!m_b3D)
        volume *= panel->m_masterVolume;
    CODA_SetSourceVolume(m_pSource, volume);
}
