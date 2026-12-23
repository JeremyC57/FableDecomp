// CODA_Process() -- the API entry for CCodaContext::Process
// Leaf: _CODA_Process@0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C336A0, 10 bytes: `mov ecx,offset CODA ; jmp`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_Process@0 (one source): the same 10 bytes on ?CODA@@3VCCodaContext@@A 0x0143BB58 and ?Process@CCodaContext@@QAEXXZ
//   0x00C3D470. Its caller is the sound thread's step 0x00C1C110.
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#include "engine/CCodaContext.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_Process()
{
    CODA.Process();
}
