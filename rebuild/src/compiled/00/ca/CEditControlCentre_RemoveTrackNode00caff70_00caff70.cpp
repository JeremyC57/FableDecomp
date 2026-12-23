// Leaf: ?Remove@CCmdQueue@@UAEJPAVCDeferredCommand@@@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::Remove(CDeferredCommand* pCmd)
{
    CAutoLock lock(&m_Lock);
    long hr = S_OK;
    CGenericList<CDeferredCommand>* pList;
    if (pCmd->IsStreamTime())
        pList = &m_listStream;
    else
        pList = &m_listPresentation;
    POSITION pos = pList->GetHeadPosition();
    while (pos && pList->Get(pos) != pCmd)
        pList->GetNext(pos);
    if (!pos) {
        hr = (long)0x80040216;
    } else {
        pList->Remove(pos);
        pCmd->Release();
        SetTimeAdvise();
    }
    return hr;
}
