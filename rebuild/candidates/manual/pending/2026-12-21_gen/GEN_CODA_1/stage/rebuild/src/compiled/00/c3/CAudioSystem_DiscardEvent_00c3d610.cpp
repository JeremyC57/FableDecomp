// CCodaContext::ReleaseSource(CCodaSource* pSource) -- release the source, take it out of the 3D or the 2D list, and put it back into the free chain or delete it
// Leaf: ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D610, 75 bytes, thiscall `ret 4`. Callers: CODA_SourceRelease 0x00C35980, Create2DSource 0x00C3DA60
//   and Create3DSource 0x00C3DB80 (which drop a source that cannot be created).
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z: the same calls in the same order (one source).
// Callees: slot 4 (Release) and slot 1 (Is3D) of the source, CCodaObjectList::Remove 0x00C3C9E0, CCodaObjectList::AddFree 0x00C3CA00, the
//   deleting destructor (slot 0).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaContext.h"
#include "engine/CCodaSource.h"

void CCodaContext::ReleaseSource(CCodaSource* pSource)
{
    pSource->Release();
    CCodaObjectList& list = pSource->Is3D() ? m_3DSources : m_2DSources;
    list.Remove(pSource);
    if (list.GetNumFree() >= 0)
        list.AddFree(pSource);
    else
        delete pSource;
}
