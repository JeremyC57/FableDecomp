// Leaf: ?Insert@CCmdQueue@@UAEJPAVCDeferredCommand@@@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::Insert(CDeferredCommand* pCmd)
{
    CAutoLock lock(&m_Lock);
    pCmd->AddRef();
    CGenericList<CDeferredCommand>* pList;
    if (pCmd->IsStreamTime())
        pList = &m_listStream;
    else
        pList = &m_listPresentation;
    POSITION pos = pList->GetHeadPosition();
    while (pos && pList->Get(pos)->GetTime() <= pCmd->GetTime())
        pList->GetNext(pos);
    if (!pos)
        pList->AddTail(pCmd);
    else
        pList->AddBefore(pos, pCmd);
    SetTimeAdvise();
    return S_OK;
}
