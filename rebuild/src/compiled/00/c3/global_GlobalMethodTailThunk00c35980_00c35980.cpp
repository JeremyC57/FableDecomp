// CODA_SourceRelease(CHANDLE hSource) -- the API entry for CCodaContext::ReleaseSource
// Leaf: _CODA_SourceRelease@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35980, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiSource.obj _CODA_SourceRelease@4 (one source): the same tail call on ?CODA@@3VCCodaContext@@A 0x0143BB58 and
//   ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z 0x00C3D610; the SDK first asks the handle for its kind (IsSource), a query the game's
//   library does not have (its class tables lack the slot). Its callers are the sound players 0x00C27A60 and 0x00C49650.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SourceRelease(CHANDLE hSource)
{
    CODA.ReleaseSource((CCodaSource*)hSource);
}
