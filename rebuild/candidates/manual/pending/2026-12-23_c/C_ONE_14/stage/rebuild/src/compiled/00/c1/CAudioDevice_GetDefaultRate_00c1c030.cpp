// CAudioResources::GetSampleRate() -- under the audio lock, fetches the capabilities of the sound library (GameCODA's _CCAPS) and returns the mixer's samples per second (+0x60)
// Leaf: ?GetSampleRate@CAudioResources@@QAEHXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C030, 54 bytes (`ret`). Descriptive name (no PDB covers this library): the
//   manifest's "GetDefaultVal<CAnimationSet>" is propagated. Caller: the landed 0x00C10BA0 (`m_pTarget->Get()` on the
//   object at +0x7BC), so this is a member that ignores `this`.
// Callees: PKCProtectionInstance::PKCProtectionInstance / ~PKCProtectionInstance @ 0x00C0FFC0 / 0x00C0FFE0 over the lock @ 0x0143BAFC, the library's
//   `__stdcall` CODA_GetCaps @ 0x00C33400 (copies the 0xA0-byte block; the landed StartTimer 0x00C1C1A0
//   reads the same +0x60 rate word).
// Shape: no EH frame (this TU is built without /EHsc); the result is held in esi across the lock's destructor; the
//   frame holds the 8-byte lock below the 0xA0-byte block.
#define FABLE_RETAIL_CAUDIORESOURCES_GETSAMPLERATE_DECL
#include "libpk/CAudioResources.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;       // 0x0143BAFC


#define FABLE_RETAIL_CODA_API
#include "engine/CodaPositionApi.h"
#include "engine/CodaCaps.h"

int CAudioResources::GetSampleRate()
{
    PKCProtectionInstance lock(&g_soundLock);
    _CCAPS caps;
    CODA_GetCaps(&caps);
    return caps.SWMixer.nSamplesPerSec;
}
