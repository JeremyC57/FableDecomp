// CodaReleaseBuffer(CSalBuffer* pBuffer) -- take the buffer off the active chain; when the list recycles, release it and put it on the free chain, else delete it
// Leaf: ?CodaReleaseBuffer@@YAXPAVCSalBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CDE0, 59 bytes, __cdecl (plain `ret`; callers 0x00C36095 `push ; call ; pop ecx`
// Identity: GameCODA 2.10 SDK CODAApi.lib defines the symbol with the same calls in the same order (CodaBuffer: CCodaObjectList::Remove and AddFree on CODA_Buffers); called by CCodaContext::Release 0x00C3D160.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODA_BUFFERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_LIFETIME
#include "engine/CCodaContext.h"
#include "engine/CSalBuffer.h"

void __cdecl CodaReleaseBuffer(CSalBuffer* pBuffer)
{
    CODA_Buffers.Remove(pBuffer);
    if (CODA_Buffers.GetNumFree() >= 0) {
        pBuffer->Release();
        CODA_Buffers.AddFree(pBuffer);
    } else
        delete pBuffer;
}
