// Leaf: ?ResetPlayback@CCodaPlayback@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 4. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
void __stdcall ProcessQueue_00c35c50(CHANDLE, long, long);
void CCodaPlayback::ResetPlayback()
{
    m_loopsLeft = 0;
    PKCProtectionInstance lock(&g_soundLock);
    ProcessQueue_00c35c50(m_pSource, 0, 0);
}
