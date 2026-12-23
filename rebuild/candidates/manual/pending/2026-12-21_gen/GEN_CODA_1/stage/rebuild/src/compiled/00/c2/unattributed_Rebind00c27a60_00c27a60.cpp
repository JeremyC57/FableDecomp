// CCodaPlayback::Detach(CSoundEventManager* manager) -- take the playback off the set's list of active playbacks, finish it (own slot 5), release its CODA source and sample under the sound lock, clear its three pointers and give it back to the set's pool
// Leaf: ?Detach@CCodaPlayback@@QAEXPAUCSoundEventManager@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27A60, 143 bytes (`ret 4`). Built under /EHsc.
// Identity: called by CSoundEvent::StopPhysical 0x00C20B50 on the event's physical playback; the three members and slot 5 (Finish 0x00C27A20) are those of the class table 0x012B4034.
// Name: descriptive (libpk has no PDB and no RTTI); Detach is the name the landed caller uses.
// Callees: CSoundEventSet::RemovePlayback 0x00C21EA0 and ReturnPlayback 0x00C22040 on the manager's set (+0x2C); 0x00C35980 (source) and 0x00C36090 (sample), landed CODA functions under descriptive names.
// Shape: the lock is taken after the list removal and the virtual call; the zero stores follow statement order (+0xC, +8, +4).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATE
#include "engine/CodaPositionApi.h"   // the CODA C API
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CCodaPlayback.h"

extern PKCCriticalSection g_soundLock;            // 0x0143BAFC
void __stdcall StdcallForward_00c3cde0(void* block);  // 0x00C36090

void CCodaPlayback::Detach(CSoundEventManager* manager)
{
    manager->m_events.RemovePlayback(this);
    Finish();
    PKCProtectionInstance lock(&g_soundLock);
    CODA_SourceRelease(m_pSource);
    StdcallForward_00c3cde0(PSample);
    m_pSource = 0;
    PSample = 0;
    PEvent = 0;
    manager->m_events.ReturnPlayback(this);
}
