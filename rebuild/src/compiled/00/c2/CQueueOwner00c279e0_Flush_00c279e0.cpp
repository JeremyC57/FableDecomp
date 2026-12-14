// CCodaPlayback::Flush() -- clear the word at +0x10, take the named scoped lock (0x00C0FFC0 with the empty wide string @ 0x0143BAFC), process the queue at +0xc (0x00C35C50 with 0, 0), release the lock (0x00C0FFE0)
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C279E0, length 64 bytes.
// Callees: the lock constructor @ 0x00C0FFC0 (an 8-byte local, the name; labelled "CTCHeroExperience::AddSuccessfulBlockParry", propagated), the `__stdcall` queue processor
// @ 0x00C35C50 (labelled "CEngineLandscapePatch::DeleteForegroundVertexBuffers", propagated), the lock destructor @ 0x00C0FFE0 ("EventQueue_ProcessWithTimeout", propagated).
// Shape: the clear scheduled between the name push and the constructor call, `this` in esi. The chunk label "CGameScriptInterface::AddGossip" is propagated; the class is named by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c279e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
