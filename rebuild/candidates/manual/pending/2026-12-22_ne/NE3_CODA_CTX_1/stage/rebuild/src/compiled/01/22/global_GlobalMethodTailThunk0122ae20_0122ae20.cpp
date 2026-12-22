// the exit-time destruction of CODA @ 0x0143BB58
// Leaf: ?GlobalMethodTailThunk_0122ae20@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AE20.
// Identity: `mov ecx,offset CODA ; jmp ~CCodaContext`, registered by the static initialiser 0x01224BA0. The name of the function is descriptive.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

void __fastcall GlobalMethodTailThunk_0122ae20()
{
    CODA.CCodaContext::~CCodaContext();
}
