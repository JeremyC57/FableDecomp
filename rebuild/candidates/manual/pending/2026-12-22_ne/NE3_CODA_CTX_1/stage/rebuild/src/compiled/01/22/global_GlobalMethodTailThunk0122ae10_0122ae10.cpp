// the exit-time destruction of CODA_Buffers @ 0x0143BC00
// Leaf: ?GlobalMethodTailThunk_0122ae10@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AE10.
// Identity: `mov ecx,offset CODA_Buffers ; jmp ~CCodaObjectList`, registered by the static initialiser 0x01224B80. The name of the function is descriptive.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODA_BUFFERS
#include "engine/CCodaContext.h"

void __fastcall GlobalMethodTailThunk_0122ae10()
{
    CODA_Buffers.CCodaObjectList::~CCodaObjectList();
}
