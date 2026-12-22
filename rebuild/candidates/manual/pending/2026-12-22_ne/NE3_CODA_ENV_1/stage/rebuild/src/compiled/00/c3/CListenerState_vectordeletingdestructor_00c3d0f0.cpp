// CCodaEnvironment::`vector deleting destructor'(unsigned int) -- one environment or an array of them, then CodaFree when bit 0 of the flags is set
// Leaf: ??_ECCodaEnvironment@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D0F0.
// Identity: slot 0 of the vtable 0x012B5A84, which ~CCodaEnvironment 0x00C3CEC0 stores; the element size is 128 and the element destructor is 0x00C3CEC0. GameCODA 2.10 SDK CODAApi.lib defines the symbol.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#define FABLE_RETAIL_CCODAENVIRONMENT_CTOR_DECLARED
#include "engine/CodaEnvironment.h"

namespace {   // Fidelity: scaffolding, not retail: the array form makes this object emit the vector deleting destructor, as CCodaContext::Create does in retail; never called
CCodaEnvironment* MakeArray(unsigned int count) { return new CCodaEnvironment[count]; }
}
