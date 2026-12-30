// CAudioDevice::GetDefaultRateRatio() -- under the audio lock, fetches the capabilities of the sound library (GameCODA's _CCAPS) and returns the float ratio of the mixer's samples per second (+0x60) to its samples per frame (+0x6C)
// Leaf: ?GetDefaultRateRatio@CAudioDevice@@QAEMXZ
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C0B0, 90 bytes (`ret`). Descriptive name (no PDB covers this library): the
//   manifest's "C3DMeshFileBoneChunk_GetDeterminantRatio" is propagated. Caller 0x00C11E90. Sibling of
//   GetDefaultRate 0x00C1C030 (same lock, same settings call).
// Callees: PKCProtectionInstance::PKCProtectionInstance / ~PKCProtectionInstance @ 0x00C0FFC0 / 0x00C0FFE0 over the lock @ 0x0143BAFC, the library's
//   `__stdcall` CODA_GetCaps @ 0x00C33400; the unsigned-to-float fix-up constant 2^32 @ 0x0122DCB4.
// Shape: both words are unsigned (`fild ; test ; jge ; fadd 2^32`); the quotient is parked in the float frame slot
//   across the lock's destructor and reloaded (`fstp [esp] ... fld [esp]`).
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;       // 0x0143BAFC


#define FABLE_RETAIL_CODA_API
#include "engine/CodaPositionApi.h"
#include "engine/CodaCaps.h"

struct CAudioDevice {
    float GetDefaultRateRatio();
};

float CAudioDevice::GetDefaultRateRatio()
{
    PKCProtectionInstance lock(&g_soundLock);
    _CCAPS caps;
    CODA_GetCaps(&caps);
    return (float)caps.SWMixer.nSamplesPerSec / (float)caps.SWMixer.nFrameSamples;
}
