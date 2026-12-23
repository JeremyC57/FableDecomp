// CBaseRenderer::GetState(DWORD dwMSecs, FILTER_STATE* State) -- DirectShow BaseClasses renbase.cpp: wait (dispatching messages) for the pending state transition; report VFW_S_STATE_INTERMEDIATE while a pause still waits for its first sample
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?GetState@CBaseRenderer@@UAGJKPAW4_FilterState@@@Z -- 77 bytes verified against Fable.exe 0x00CA6620
// Leaf: ?GetState@CBaseRenderer@@UAGJKPAW4_FilterState@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA6620, 77 bytes (+3 int3). __stdcall (STDMETHODIMP, `ret 0Ch`); IMediaFilter::GetState,
//   so `this` is the IBaseFilter sub-object (+0x0C): m_evComplete (+0x5C) reads [this+0x50], m_State (+0x14) [this+8].
// Callee: WaitDispatchingMessages 0x00CB09A0 (wxutil.cpp, WINAPI, defaults hwnd=NULL, uMsg=0, hEvent=NULL).
// Shape: renbase.cpp verbatim; both arms store `*State = m_State` and return their own code.
// Label: manifest "Thread_WaitAndGetStatus" is a descriptive placeholder; the real name is the strmbase member.
// Layout: engine/CBaseVideoRenderer.h, opt-in FABLE_RETAIL_STRMBASE_TABLES (the SDK signatures of the interface slots).
#define FABLE_RETAIL_CBASEVIDEORENDERER
#define FABLE_RETAIL_STRMBASE_TABLES
#include "engine/CBaseVideoRenderer.h"
struct HWND__;
unsigned long __stdcall WaitDispatchingMessages(void* hObject, unsigned long dwWait, HWND__* hwnd = 0, unsigned int uMsg = 0, void* hEvent = 0);   // 0x00CB09A0 (wxutil.cpp)
#define VFW_S_STATE_INTERMEDIATE ((long)0x00040237L)
#define WAIT_TIMEOUT 258L

long __stdcall CBaseRenderer::GetState(unsigned long dwMSecs, FILTER_STATE* State)
{
    CheckPointer(State, E_POINTER);

    if (WaitDispatchingMessages(m_evComplete, dwMSecs) == WAIT_TIMEOUT) {
        *State = m_State;
        return VFW_S_STATE_INTERMEDIATE;
    }
    *State = m_State;
    return NOERROR;
}
