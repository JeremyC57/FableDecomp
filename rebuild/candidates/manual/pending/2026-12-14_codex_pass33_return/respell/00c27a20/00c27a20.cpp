// Leaf: ?Finish@CCodaPlayback@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 5. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
struct CMailboxTarget;
void __stdcall NotifyTarget(CMailboxTarget*, long, long);
void CCodaPlayback::Finish()
{
    PKCProtectionInstance lock(&g_soundLock);
    NotifyTarget(static_cast<CMailboxTarget*>(m_pSource), 0, 0);
    m_bLooping = false;
}
