// CODA_SourceReleaseEnvelopes(CHANDLE hSource, __int64 rtRelease) -- C API of the sound library: lets the envelopes of a source fade out; a source without envelopes stops
// Leaf: _CODA_SourceReleaseEnvelopes@12
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35C50, 60 bytes, __stdcall (`ret 0Ch`); caller 0x00C279E0.
// Name (descriptive, one source: GameCODA SDK 2.10, CODA/lib/Win32/CODAApi.lib, object ApiSource.obj; prototype in CODA/include/CODA.h line 847). Both bodies test the status word at +0x10 against 0x13 and the
//   envelope pointers at +0x2C and +0x30, then call CCodaSource::Stop (0x00C43980) or CCodaSource::ReleaseEnvelopes (0x00C43370). The SDK build first checks the
//   handle through its class table, retail does not, so the bytes differ.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceReleaseEnvelopes(CHANDLE hSource, __int64 rtRelease)
{
    CCodaSource* pSource = static_cast<CCodaSource*>(hSource);
    if (pSource->GetPlayStatus() & 0x13) {
        if (pSource->GetParams().pLevelEnv == 0 && pSource->GetParams().pMultiEnv == 0)
            pSource->Stop(rtRelease);
        else
            pSource->ReleaseEnvelopes(rtRelease);
    }
}
