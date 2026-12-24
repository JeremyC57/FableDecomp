// CCodaPlayback::Finish() -- under the module's scoped lock, stops the source at +0x0C now (time 0) and clears the pending flag at +0x24
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27A20, length 51 bytes (the 64-byte catalog row ends in int3 padding).
// Callees: PKCProtectionInstance::PKCProtectionInstance @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (8-byte lock over the global
//          @ 0x0143BAFC), CODA_SourceStop @ 0x00C35C30.
// Label: the manifest's "CTCInventory::ProcessInventoryInputLeft" is propagated; the body is a virtual
//        (vtable 0x012B4048, no RTTI) of the 0x00C2xxxx script module, so the class is named by address.
// Shape: no EH frame (the TU is built without /EHsc); the flag clear sits between the call and the
//        lock's destructor exactly as written.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27a20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Finish@CCodaPlayback@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: Playback table 012B4034 slot 5. See PROOF.md for old bindings.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"
extern PKCCriticalSection g_soundLock;
void CCodaPlayback::Finish()
{
    PKCProtectionInstance lock(&g_soundLock);
    CODA_SourceStop(m_pSource, 0);
    m_bLooping = false;
}
