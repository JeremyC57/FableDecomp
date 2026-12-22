// CODA_EnvironmentRelease(CCodaEnvironment* pEnvironment) -- the library entry point: hand the environment to the context
// Leaf: _CODA_EnvironmentRelease@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33990, 10 bytes: `mov ecx, offset 0x0143BB58 ; jmp 0x00C3D6A0`.
// Identity: calls CCodaContext::ReleaseEnvironment 0x00C3D6A0 on CODA. GameCODA 2.10 SDK CODAApi.lib defines the symbol (Coda.obj) with the same call.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"

extern "C" void __stdcall CODA_EnvironmentRelease(CCodaEnvironment* pEnvironment)
{
    CODA.ReleaseEnvironment(pEnvironment);
}
