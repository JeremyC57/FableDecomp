// CreateCodaContext(void* hWnd, unsigned long) -- start the GameCODA library: the full HRTF filters, the default platform description with a mixer frame of 80 ms, no hardware acceleration asked for and the window hWnd; returns the context or 0
// Leaf: ?CreateCodaContext@@YIPAXPAXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1C1A0, 100 bytes, a __fastcall free function (plain `ret`; edx is not read). Its only caller is the sound
//   system's factory 0x00C096E0, which passes two words of its setup and builds the sound system when the result is not 0.
// Name: descriptive (libpk has no PDB and no RTTI): what the body does, which is to call CODA_Create. Was StartTimer, and LookupSteeringWorldEntry
//   in the caller; the calls and the two records show neither a timer nor an entry.
// Callees (GameCODA 2.10 SDK names): CODA_HRTFFull 0x00C33770, CODA_GetCaps 0x00C33400, CODA_GetPlatformDefaults 0x00C33470, CODA_DebugSetMessages
//   0x00C333E0, CODA_Create 0x00C334D0.
// Shape: bDisableHWAcceleration is stored before CODA_GetPlatformDefaults fills the record, which then clears it again (retail's own order).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CodaPlatformDesc.h"
#include "engine/CodaCaps.h"
#include "engine/CodaPositionApi.h"

CHANDLE __fastcall CreateCodaContext(void* hWnd, unsigned long)
{
    CODA_HRTFFull();
    _CCAPS caps;
    CODA_GetCaps(&caps);
    CPLATFORMDESC platform;
    platform.bDisableHWAcceleration = 1;
    CODA_GetPlatformDefaults(&platform);
    platform.nSWMixFrameSamples = caps.SWMixer.nSamplesPerSec * 80 / 1000;
    platform.hWnd = hWnd;
    CODA_DebugSetMessages(0);
    return CODA_Create(0, &platform);
}
