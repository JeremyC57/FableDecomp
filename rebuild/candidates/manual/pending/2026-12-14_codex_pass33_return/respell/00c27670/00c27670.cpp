// Leaf: ?SetSourcePropertyFC@CCodaPlayback@@UAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 6. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
extern "C" void __stdcall CodaSource_SetPropertyFCUnlessAccepted(CHANDLE, float);
void CCodaPlayback::SetSourcePropertyFC(float value)
{
    PKCProtectionInstance lock(&g_soundLock);
    CodaSource_SetPropertyFCUnlessAccepted(m_pSource, value);
}
