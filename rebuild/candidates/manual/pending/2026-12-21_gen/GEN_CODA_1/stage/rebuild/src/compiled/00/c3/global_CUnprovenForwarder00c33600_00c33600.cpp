// CODA_SetCoordinateSystem(CCOORDINATES coords) -- the API entry for CCodaContext::SetCoords
// Leaf: _CODA_SetCoordinateSystem@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33600, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_SetCoordinateSystem@4 (one source): the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and
//   ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z 0x00C3D310. Its caller is CAudioResources::CAudioResources 0x00C1C700, with 0 (C_COORDS_LHS).
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_SetCoordinateSystem(CCOORDINATES coords)
{
    CODA.SetCoords(coords);
}
