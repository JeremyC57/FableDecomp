// CODA_2DSourceCreate(unsigned int ffCaps) -- check the capability flags of a 2D source (error -3 for an unknown bit, for C_CAPS 0x2000 with 0x80 and for 0x2000 with 0x1000), then create it
// Leaf: _CODA_2DSourceCreate@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C35EC0, 89 bytes, __stdcall `ret 4`.
// Name: GameCODA 2.10 SDK CODAApi.lib, Api2DSource.obj _CODA_2DSourceCreate@4 (one source): the same tests and calls on ?CODA@@3VCCodaContext@@A 0x0143BB58:
//   ?SetError@CCodaContext@@QAEXH@Z 0x00C3D090 and ?Create2DSource@CCodaContext@@QAEPAVCCoda2DSource@@I@Z 0x00C3DA60.
// Shape: `ffCaps & 0x2000` is computed once into esi and used again by the third test; bit 7 is tested as `test bl,bl ; jns`.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODACONTEXT_SETERROR_CALL
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" CHANDLE FABLE_STDCALL CODA_2DSourceCreate(unsigned int ffCaps)
{
    if (ffCaps & 0xFFF8C000)
        CODA.SetError(-3);
    if ((ffCaps & 0x2000) && (ffCaps & 0x80))
        CODA.SetError(-3);
    if ((ffCaps & 0x2000) && (ffCaps & 0x1000))
        CODA.SetError(-3);
    return CODA.Create2DSource(ffCaps);
}
