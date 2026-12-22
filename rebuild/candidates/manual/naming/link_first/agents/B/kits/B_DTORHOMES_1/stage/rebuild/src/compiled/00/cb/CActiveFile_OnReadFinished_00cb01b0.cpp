// CAMEvent::~CAMEvent() -- close the event handle when there is one
// Leaf: ??1CAMEvent@@QAE@XZ
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/wxutil.cpp) ??1CAMEvent@@QAE@XZ -- 14 bytes verified against Fable.exe 0x00CB01B0
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);   // IAT 0x0143FE30 = KERNEL32.dll!CloseHandle
class CAMEvent {                                            // wxutil.h, the model of the landed 0x00CA6370
protected:
    void* m_hEvent;                                         // HANDLE
public:
    ~CAMEvent();
};
CAMEvent::~CAMEvent()
{
    if (m_hEvent)
        CloseHandle(m_hEvent);
}
