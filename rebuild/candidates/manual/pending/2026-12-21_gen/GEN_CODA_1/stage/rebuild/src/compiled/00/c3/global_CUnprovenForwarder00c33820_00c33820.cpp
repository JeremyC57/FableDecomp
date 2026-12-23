// CODA_ListenerRelease(CHANDLE hListener) -- the API entry for CCodaContext::ReleaseListener
// Leaf: _CODA_ListenerRelease@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33820, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiListener.obj _CODA_ListenerRelease@4 (one source): the same tail call on ?CODA@@3VCCodaContext@@A 0x0143BB58 and
//   ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z 0x00C3D660; the SDK first asks the handle for its kind (IsListener), a query the game's
//   library does not have (its class tables lack the slot). Its caller is CAudioResources::~CAudioResources 0x00C1C230.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_ListenerRelease(CHANDLE hListener)
{
    CODA.ReleaseListener((CCodaListener*)hListener);
}
