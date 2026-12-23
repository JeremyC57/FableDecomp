// CCodaContext::ReleaseListener(CCodaListener* pListener) -- release the listener, take it out of the list, and put it back into the free chain or delete it
// Leaf: ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D660, 62 bytes, thiscall `ret 4`. Callers: CODA_ListenerRelease 0x00C33820 and CreateListener 0x00C3DCD0.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z: the same calls in the same order, on the
//   list m_Listeners (one source); its Release is virtual, the game's is expanded in line (the store of 0x80000000 into m_ffUpdate).
// Callees: CCodaObjectList::Remove 0x00C3C9E0, CCodaObjectList::AddFree 0x00C3CA00, the deleting destructor (slot 0).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaContext.h"
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

void CCodaContext::ReleaseListener(CCodaListener* pListener)
{
    pListener->Release();
    m_Listeners.Remove(pListener);
    if (m_Listeners.GetNumFree() >= 0)
        m_Listeners.AddFree(pListener);
    else
        delete pListener;
}
