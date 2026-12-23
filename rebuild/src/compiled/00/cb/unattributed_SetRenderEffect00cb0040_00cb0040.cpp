// Leaf: ?SetSyncSource@CCmdQueue@@UAEJPAUIReferenceClock@@@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::SetSyncSource(IReferenceClock* pClock)
{
    CAutoLock lock(&m_Lock);
    if (pClock)
        pClock->AddRef();
    if (m_pClock) {
        if (m_dwAdvise) {
            m_pClock->Unadvise(m_dwAdvise);
            m_dwAdvise = 0;
        }
        m_pClock->Release();
    }
    m_pClock = pClock;
    SetTimeAdvise();
    return S_OK;
}
