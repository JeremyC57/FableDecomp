// Leaf: ?New@CCmdQueue@@UAEJPAPAVCDeferredCommand@@PAUIUnknown@@NPAU_GUID@@JFJPAUtagVARIANT@@3PAFH@Z
// Flags: /EHsc
#include "engine/CCmdQueue.h"

long CCmdQueue::New(CDeferredCommand** ppCmd, IUnknown* pUnk, double time, _GUID* iid, long dispidMethod, short wFlags, long cArgs,
                    tagVARIANT* pDispParams, tagVARIANT* pvarResult, short* puArgErr, int bStream)
{
    CAutoLock lock(&m_Lock);
    long hr = S_OK;
    *ppCmd = 0;
    CDeferredCommand* pCmd = new CDeferredCommand(this, 0, &hr, pUnk, time, iid, dispidMethod, wFlags, cArgs, pDispParams, pvarResult, puArgErr, bStream);
    long hrResult;
    if (pCmd == 0) {
        hrResult = E_OUTOFMEMORY;
    } else {
        hrResult = hr;
        *ppCmd = pCmd;
    }
    return hrResult;
}
