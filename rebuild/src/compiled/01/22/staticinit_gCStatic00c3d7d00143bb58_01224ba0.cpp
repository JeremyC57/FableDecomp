// dynamic initialiser of CODA @ 0x0143BB58 -- constructs the context object, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224BA0, oracle length 22 bytes.
// Identity: compiler-generated for the static object; GameCODA 2.10 SDK CODAApi.lib defines the symbol ?CODA@@3VCCodaContext@@A. The destructor thunk is 0x0122AE20.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

CCodaContext CODA;
