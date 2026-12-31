// CCodaContext::CreateListener() -- take a listener from the free chain or make a new one, create it and put it into the list; error -9 when there is none
// Leaf: ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3DCD0, 260 bytes, thiscall, plain `ret`. Its caller is CODA_ListenerCreate 0x00C33810.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?CreateListener@CCodaContext@@QAEPAVCCodaListener@@XZ: the same steps on the same members
//   (m_nMaxListeners +0x74, m_Listeners +0x44); one source.
// Callees: CCodaObjectList::GetFree 0x00C3C9A0, CodaMalloc 0x00C3C360, CCodaObject::CCodaObject 0x00C4CF20, CCodaListener::Create 0x00C40410,
//   ReleaseListener 0x00C3D660, CCodaObjectList::RemoveFree 0x00C3CA30, CCodaObjectList::Add 0x00C3C9B0. SetError is expanded in line
//   (CODA_Error 0x0143BB48, CODA.m_pfnErrorCallback 0x0143BBD4).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_CREATE3D
#define FABLE_RETAIL_CCODACONTEXT_LISTENERS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW   // 0x00C3D9A0 frees the array with CodaFree 0x00C3C370
#include "engine/CCodaContext.h"
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

CCodaListener* CCodaContext::CreateListener()
{
    CCodaListener* pListener = 0;
    if (m_nMaxListeners > 0) {
        pListener = static_cast<CCodaListener*>(m_Listeners.GetFree());
    } else if (m_nMaxListeners == -1) {
        pListener = new CCodaListener;
    } else {
        CODA.SetError(-9);
    }
    if (!pListener)
        return 0;
    if (!pListener->Create()) {
        ReleaseListener(pListener);
        pListener = 0;
    }
    if (m_nMaxListeners > 0)
        m_Listeners.RemoveFree();
    m_Listeners.Add(pListener);
    return pListener;
}

// Fidelity: scaffolding, not retail text: CCodaContext::Create 0x00C3DFD0, in the same SDK file, makes the listeners as an array, so the class table holds the
// vector deleting destructor 0x00C3D9A0. The array form here makes this unit emit the same one. Never called.
namespace {
CCodaListener* CreateListeners(unsigned int count) { return new CCodaListener[count]; }
}
