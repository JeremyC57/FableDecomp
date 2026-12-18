// Leaf: ??1CMsgThread@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00CB0F10. Verified 172-byte message thread destructor. Waits for exit and consumes all remaining messages before clearing the list and closing the semaphore.
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxutil.cpp) ??1CMsgThread@@QAE@XZ -- 172 bytes verified against Fable.exe 0x00CB0F10
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);   // IAT 0x0143FEAC
extern "C" __declspec(dllimport) long __stdcall CloseHandle(void* handle);                                               // IAT 0x0143FE30
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);                                   // IAT 0x0143FDE4

struct CNode_00cb0f10 { };

struct CNodeList_00cb0f10 {                // +0xc, 0x18 bytes
    CNode_00cb0f10* m_pHead;               // +0
    unsigned char _body[0x14];
    CNode_00cb0f10* Remove(CNode_00cb0f10** cursor);   // 0x00CB1380
    void Clear();                          // 0x00CB1340
    ~CNodeList_00cb0f10();                 // 0x00CB1890
};

struct CCriticalSection_00cb0f10 {         // +0x24, 0x18 bytes
    unsigned char m_section[0x18];
    ~CCriticalSection_00cb0f10() { DeleteCriticalSection(m_section); }
};

struct CMsgThread {
    long m_0;
    long m_4;
    void* m_hThread;                       // +8
    CNodeList_00cb0f10 m_nodes;            // +0xc
    CCriticalSection_00cb0f10 m_lock;      // +0x24
    void* m_hEvent;                        // +0x3c
    ~CMsgThread();
};

CMsgThread::~CMsgThread()
{
    if (m_hThread) {
        WaitForSingleObject(m_hThread, 0xFFFFFFFF);
        CloseHandle(m_hThread);
    }
    CNode_00cb0f10* cursor = m_nodes.m_pHead;
    while (cursor)
        delete m_nodes.Remove(&cursor);
    m_nodes.Clear();
    if (m_hEvent)
        CloseHandle(m_hEvent);
}