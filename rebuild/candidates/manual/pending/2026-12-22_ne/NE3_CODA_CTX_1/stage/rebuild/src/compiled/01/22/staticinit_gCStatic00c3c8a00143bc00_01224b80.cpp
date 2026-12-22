// dynamic initialiser of CODA_Buffers @ 0x0143BC00 -- constructs the list, then registers its destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x01224B80, oracle length 22 bytes.
// Identity: compiler-generated for the static object; GameCODA 2.10 SDK CODAApi.lib defines the symbol ?CODA_Buffers@@3VCCodaObjectList@@A. The destructor thunk is 0x0122AE10.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODA_BUFFERS
#include "engine/CCodaContext.h"

CCodaObjectList CODA_Buffers;
