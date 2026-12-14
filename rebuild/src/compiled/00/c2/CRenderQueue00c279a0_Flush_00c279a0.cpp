// CCodaPlayback::Flush() -- under the profile lock at 0x0143BAFC, clear the pending count and, unless the queue is suspended, play its source handle with CODA_SourcePlay @ 0x00C35DD0 (not looping)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C279A0, length 59 bytes.
// Callees: PKCProtectionInstance::PKCProtectionInstance(void*) @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (the 8-byte scoped lock, landed shape), the `__stdcall`
// submit @ 0x00C35DD0 (buffer at +0xc, flag 0; manifest "CDrawAutoPickups_ShouldRender" is propagated). Shape: the flag byte at +0x24 is tested
// before the zero store at +0x10 is emitted (the scheduler sinks the store next to the branch). The class is named by address (the chunk label
// "CDraw2DText::ClearPrimitivesIfNecessary" is propagated).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c279a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
