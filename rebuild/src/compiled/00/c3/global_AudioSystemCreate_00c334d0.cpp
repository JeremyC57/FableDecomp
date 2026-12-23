// CODA_Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- create the library's context; returns it, or 0 when that fails
// Leaf: _CODA_Create@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C334D0, 32 bytes, __stdcall `ret 8`. Its caller is 0x00C1C1A0.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_Create@8 has the same 32 bytes and the same call and variable (one source): CCodaContext::Create 0x00C3DFD0 on CODA 0x0143BB58.
// Shape: `ok ? &CODA : 0` is `neg al ; sbb eax,eax ; and eax,offset CODA`.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaContext.h"

extern "C" CCodaContext* __stdcall CODA_Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform)
{
    return CODA.Create(pResources, pPlatform) ? &CODA : 0;
}
