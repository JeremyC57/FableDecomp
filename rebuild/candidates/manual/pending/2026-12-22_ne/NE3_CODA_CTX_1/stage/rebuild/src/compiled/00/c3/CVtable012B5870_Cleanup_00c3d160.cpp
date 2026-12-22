// CCodaContext::Release() -- release the object lists, the source, listener and environment memory, the buffers still flagged for release, the EAX context and the platform
// Leaf: ?Release@CCodaContext@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D160.
// Identity: slot 1 of the vtable 0x012B5870; called by ~CCodaContext 0x00C3CB30. GameCODA 2.10 SDK CODAApi.lib defines the symbol: the same calls in the same order (four times CCodaObjectList::Release, the array deletes, CODA_Buffers, CodaReleaseBuffer).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_ISCREATED
#define FABLE_RETAIL_CCODA_BUFFERS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#include "engine/CCodaContext.h"
#include "engine/CSalPlatform.h"
#include "engine/CCoda2DSource.h"
#include "engine/CCoda3DSource.h"
#include "engine/CCodaListener.h"
#include "engine/CCodaEAX.h"
#include "engine/CSalBuffer.h"

void CCodaContext::Release()
{
    if (m_pSal == 0)
        return;
    m_2DSources.Release();
    m_3DSources.Release();
    m_Listeners.Release();
    m_Environments.Release();
    if (m_2DSourceMem) { delete[] m_2DSourceMem; m_2DSourceMem = 0; }
    if (m_3DSourceMem) { delete[] m_3DSourceMem; m_3DSourceMem = 0; }
    if (m_ListenerMem) { delete[] m_ListenerMem; m_ListenerMem = 0; }
    if (m_EnvironmentMem) { delete[] m_EnvironmentMem; m_EnvironmentMem = 0; }
    if (CODA_Buffers.IsCreated()) {
        CSalBuffer* pBuffer = (CSalBuffer*)CODA_Buffers.GetObjects();
        while (pBuffer) {
            CSalBuffer* pNext = (CSalBuffer*)pBuffer->GetNext();
            if (pBuffer->IsRemote())
                CodaReleaseBuffer(pBuffer);
            pBuffer = pNext;
        }
    }
    if (m_EAX) {
        m_EAX->Release();
        delete m_EAX;
        m_EAX = 0;
    }
    delete m_pSal;
    m_pSal = 0;
}
