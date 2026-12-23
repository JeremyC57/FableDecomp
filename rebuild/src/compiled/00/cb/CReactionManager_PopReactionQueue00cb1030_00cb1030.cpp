// Leaf: ?GetThreadMsg@CMsgThread@@UAEXPAVCMsg@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00CB1030. Verified 197-byte worker loop. Takes a queued CMsg under the lock or waits on the semaphore, then copies the 16-byte record and frees it.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxutil.cpp) ?GetThreadMsg@CMsgThread@@UAEXPAVCMsg@@@Z -- 197 bytes verified against Fable.exe 0x00CB1030
// Callee (CX1 CX1_BLIST_1): the queue pop is wxutil.cpp's `m_ThreadQueue.RemoveHead()`, the inline CGenericList<CMsg>::RemoveHead over
//   the protected CBaseList::RemoveHeadI 0x00CB1900 (vendor-proof spelling ?RemoveHeadI@CBaseList@@IAEPAXXZ); it was bound as a made-up queue Pop.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);   // IAT 0x0143FEAC


struct SReaction_00cb1030 {                // 16-byte POD record
    long m_a, m_b, m_c, m_d;
};

class CMsg : public SReaction_00cb1030 {};

// wxutil.h: the thread queue is a CGenericList<CMsg> (the shared engine/CBaseList.h, the vendor wxlist.h model); its inline RemoveHead()
// is the protected CBaseList::RemoveHeadI 0x00CB1900.
#include "engine/CBaseList.h"
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CBaseVideoRenderer.h"      // CCritSec, CAutoLock (wxutil.h)

struct CMsgThread {
    unsigned char _pad[8];
    CGenericList<CMsg> m_ThreadQueue;      // +0xc
    CCritSec m_Lock;                       // +0x24
    void* m_hEvent;                        // +0x3c
    long m_waiters;                        // +0x40
    virtual void GetThreadMsg(CMsg* out);
};

void CMsgThread::GetThreadMsg(CMsg* out)
{
    SReaction_00cb1030* reaction;
    for (;;) {
        {
            CAutoLock lck(&m_Lock);
            reaction = m_ThreadQueue.RemoveHead();
            if (reaction)
                break;
            ++m_waiters;
        }
        WaitForSingleObject(m_hEvent, 0xFFFFFFFF);
    }
    static_cast<SReaction_00cb1030&>(*out) = *reaction;
    delete reaction;
}
