// CCodaContext::~CCodaContext() -- release everything, then the four object lists and the root object go
// Leaf: ??1CCodaContext@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3CB30, oracle length 122 bytes. Built under /EHsc.
// Identity: destructor of the class whose vtable 0x012B5870 the constructor 0x00C3D7D0 stores; the static object at 0x0143BB58 is the landed CODA. GameCODA 2.10 SDK CODAApi.lib defines the symbol (CodaContext.obj): the same calls in the same order, Release and four times ~CCodaObjectList. It was ~CTCFishingSpot, a propagated label.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#include "engine/CCodaContext.h"

CCodaContext::~CCodaContext()
{
    Release();
}
