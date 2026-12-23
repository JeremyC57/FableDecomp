// CODA_ListenerCreate() -- the API entry for CCodaContext::CreateListener
// Leaf: _CODA_ListenerCreate@0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33810, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiListener.obj _CODA_ListenerCreate@0 (one source): the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and
//   ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ 0x00C3DCD0. Its caller is CAudioResources::CAudioResources 0x00C1C700.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" CHANDLE FABLE_STDCALL CODA_ListenerCreate()
{
    return CODA.CreateListener();
}
