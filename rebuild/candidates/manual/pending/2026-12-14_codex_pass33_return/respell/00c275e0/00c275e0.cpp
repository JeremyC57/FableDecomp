// Leaf: ?SetSourceProperty20@CCodaPlayback@@UAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 0. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;
extern "C" void __stdcall New_c35b10(CHANDLE, float);
void CCodaPlayback::SetSourceProperty20(float value)
{
    PKCProtectionInstance lock(&g_soundLock);
    New_c35b10(m_pSource, value);
}
