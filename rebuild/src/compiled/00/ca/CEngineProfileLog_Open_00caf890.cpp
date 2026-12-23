// Leaf: ?EndRun@CCmdQueue@@UAEJXZ
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::EndRun()
{
    CAutoLock lock(&m_Lock);
    m_bRunning = 0;
    SetTimeAdvise();
    return S_OK;
}
