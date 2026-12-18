// Leaf: ??1CAMThread@@UAE@XZ
// Retail 0x00CB0D20. Verified 83-byte worker destructor. Atomically removes the thread handle and closes it after joining, then destroys locks and events.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxutil.cpp) ??1CAMThread@@UAE@XZ -- 83 bytes verified against Fable.exe 0x00CB0D20
extern "C" __declspec(dllimport) long __stdcall InterlockedExchange(long volatile* target, long value);   // IAT 0x0143FF00
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);   // IAT 0x0143FEAC
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);                      // IAT 0x0143FE30
struct _RTL_CRITICAL_SECTION { unsigned char _body[0x18]; };
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);   // IAT 0x0143FDE4

struct __declspec(novtable) CAMThread {

    void*                 m_hEventA;               // +0x04
    void*                 m_hEventB;               // +0x08
    unsigned char         _pad0c[8];
    long m_hThread;               // +0x14
    _RTL_CRITICAL_SECTION m_sectionA;              // +0x18
    _RTL_CRITICAL_SECTION m_sectionB;              // +0x30
    virtual ~CAMThread();
};

CAMThread::~CAMThread()
{
    void* thread = (void*)InterlockedExchange(&m_hThread, 0);
    if (thread) {
        WaitForSingleObject(thread, 0xffffffff);
        CloseHandle(thread);
    }
    DeleteCriticalSection(&m_sectionB);
    DeleteCriticalSection(&m_sectionA);
    if (m_hEventB)
        CloseHandle(m_hEventB);
    if (m_hEventA)
        CloseHandle(m_hEventA);
}