// CODA_Release(object) -- the library's exported release: slot 1 of the object.
// Leaf: _CODA_Release@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C334F0.
#define FABLE_RETAIL_CCODACONTEXT_SETERROR
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#include "engine/CCodaContext.h"
extern "C" void __stdcall CODA_Release(void* object)
{
    static_cast<CCodaContext*>(object)->Release();
}
