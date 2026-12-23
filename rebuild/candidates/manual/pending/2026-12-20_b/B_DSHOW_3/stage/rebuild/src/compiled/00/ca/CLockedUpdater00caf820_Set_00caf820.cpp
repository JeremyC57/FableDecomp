// Leaf: ?Run@CCmdQueue@@UAEJ_J@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::Run(REFERENCE_TIME tStreamTimeOffset)
{
    CAutoLock lock(&m_Lock);
    m_StreamTimeOffset = tStreamTimeOffset;
    m_bRunning = 1;
    SetTimeAdvise();
    return S_OK;
}
