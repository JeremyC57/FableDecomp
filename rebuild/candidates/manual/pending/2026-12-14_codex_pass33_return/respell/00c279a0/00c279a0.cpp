// Leaf: ?ResetLoopCount@CCodaPlayback@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 3. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
extern "C" long __stdcall CODA_SourcePlay(CHANDLE, long);
void CCodaPlayback::ResetLoopCount()
{
    PKCProtectionInstance lock(&g_soundLock);
    m_loopsLeft = 0;
    if (!m_bLooping)
        CODA_SourcePlay(m_pSource, 0);
}
