// Leaf: ??1CMsgThread@@QAE@XZ
// Name: the member at +0x24 is the DirectShow CCritSec (wxutil.h), destructor 0x00CA4870.
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00CB0F10. Verified 172-byte message thread destructor. Waits for exit and consumes all remaining messages before clearing the list and closing the semaphore.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxutil.cpp) ??1CMsgThread@@QAE@XZ -- 172 bytes verified against Fable.exe 0x00CB0F10
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);   // IAT 0x0143FEAC
extern "C" __declspec(dllimport) long __stdcall CloseHandle(void* handle);                                               // IAT 0x0143FE30
#define FABLE_RETAIL_CCRITSEC_DTOR
#include "engine/CBaseVideoRenderer.h"
// wxutil.h: the thread queue is a CGenericList<CMsg> (engine/CBaseList.h, the SDK's wxlist.h). GetNext is CBaseList::GetNextI 0x00CB1380,
// RemoveAll 0x00CB1340, and the member's destructor ~CBaseList 0x00CB1890.
#define FABLE_RETAIL_CBASELIST_POSITIONS
#include "engine/CBaseList.h"

class CMsg;

struct CMsgThread {
    long m_0;
    long m_4;
    void* m_hThread;                       // +8
    CGenericList<CMsg> m_ThreadQueue;      // +0xc
    CCritSec m_lock;      // +0x24
    void* m_hEvent;                        // +0x3c
    ~CMsgThread();
};

CMsgThread::~CMsgThread()
{
    if (m_hThread) {
        WaitForSingleObject(m_hThread, 0xFFFFFFFF);
        CloseHandle(m_hThread);
    }
    POSITION pos = m_ThreadQueue.GetHeadPosition();
    while (pos) {
        CMsg* pMsg = m_ThreadQueue.GetNext(pos);
        delete pMsg;
    }
    m_ThreadQueue.RemoveAll();
    if (m_hEvent)
        CloseHandle(m_hEvent);
}