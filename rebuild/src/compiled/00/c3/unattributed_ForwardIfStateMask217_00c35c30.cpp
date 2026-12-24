// CODA_SourceStop(CHANDLE hSource, __int64 rtStop) -- C API of the sound library: stops a source that is playing, at the given time
// Leaf: _CODA_SourceStop@12
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35C30, 31 bytes, __stdcall (`ret 0Ch`); callers 0x00C27A20 and 0x00C49650.
// Name (descriptive, one source: GameCODA SDK 2.10, CODA/lib/Win32/CODAApi.lib, object ApiSource.obj; prototype in CODA/include/CODA.h line 733). Both bodies test the status word at +0x10 against 0x217 and then
//   hand the 64-bit time to CCodaSource::Stop (0x00C43980). The SDK build first checks the handle through its class table, retail does not, so the bytes differ.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#define FABLE_RETAIL_CODA_SOURCE_API
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceStop(CHANDLE hSource, __int64 rtStop)
{
    CCodaSource* pSource = static_cast<CCodaSource*>(hSource);
    if (pSource->IsPlaying())
        pSource->Stop(rtStop);
}
