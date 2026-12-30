// CTimerHost::CTimerHost(float rate, long arg, PKCTimerTarget* target, const PKCThreadParams* params) -- build the timer part at +0 (rate, arg, target; vtable 0x012B3FA0), clear the worker pointer at +0x14, create the worker thread over this object with the caller's thread parameters, and raise the "EMEM" warning (PKCTimerManager.cpp line 10) when the allocation fails
// Leaf: ??0CTimerHost@@QAE@MJPAUPKCTimerTarget@@PBUPKCThreadParams@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25B10, 268 bytes (+ int3 padding), thiscall `ret 10h`, EH-framed (state 0: the
//   allocation freed if the worker constructor throws; state 1: the warning string).
// Identity (descriptive; libpk has no PDB or RTTI): the 0x18-byte object the CSoundEventManager constructor 0x00C11D00
//   allocates at 0x00C11E97 and keeps at +0x7C4 (`new` 0x18, then this constructor with 50.0f, 0, the manager's +0x7BC
//   part as the timer target and the {0x3000, 15} thread parameters).
//   Its first 0x14 bytes are the timer part whose constructor 0x00C25A20 is the only store of vtable 0x012B3FA0 (slot 0
//   PKCTimerManager::ThreadMain 0x00C259E0: the loop over +4 shutdown flag, +8 target, +0xC float rate); this constructor
//   stores no vtable of its own, so that part is a MEMBER, not a base (the chunk 587 rule). The worker pointer +0x14 is
//   what 0x00C25C20 destroys after PKCTimerManager::InitiateShutdown 0x00C25A50; ~CSoundEventManager 0x00C13470 calls
//   0x00C25C20 and then operator delete on +0x7C4, so that row is ~CTimerHost.
// Callees: PKCTimerManager::PKCTimerManager 0x00C25A20,
//   operator new 0x00BFEA1A, PKCThreadManager::PKCThreadManager 0x00C355E0;
//   the trace text of engine/CString.h: operator<< 0x00C0DEC0 / 0x00C0DF00,
//   ~CString 0x00C0BA40, CDebugBreak 0x00C16750, _afxPchNil 0x0139C900, g_pfnAssertHook 0x0143BB2C.
// Classes: libpk/PKCTimerManager.h and libpk/PKCThreadManager.h.
// Shape: `m_pThread(0)` in the init list, then `m_pThread = new ...` (the zero store before the allocation); the warning
//   is the library's block (`{ CString line; ...; if (hook) hook(line); } CDebugBreak();`).
void* __cdecl operator new(unsigned int size);   // 0x00BFEA1A

#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKCTimerManager.h"

CTimerHost::CTimerHost(float rate, long arg, PKCTimerTarget* target, const PKCThreadParams* params)
    : m_timer(rate, arg, target), m_pThread(0)
{
    m_pThread = new PKCThreadManager(this, params);
    if (!m_pThread) {
        {
            CString line;
            line << ".\\PKCTimerManager.cpp" << "(" << (long)10 << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
