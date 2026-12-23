// Behaviour test for WaitDispatchingMessages (0x00CB09A0); runs the row's own code with the Win32 calls replaced by recording stand-ins:
// the wait goes on over messages, the thread's priority is raised once and put back, and a pending posted message is followed by one "AMUnblock".
#include <cstdio>
#include <cwchar>
#define dllimport nothrow
#define GetTickCount T_GetTickCount
#define WaitForMultipleObjects T_WaitForMultipleObjects
#define MsgWaitForMultipleObjects T_MsgWaitForMultipleObjects
#define PeekMessageW T_PeekMessageW
#define DispatchMessageW T_DispatchMessageW
#define GetCurrentThread T_GetCurrentThread
#define GetThreadPriority T_GetThreadPriority
#define SetThreadPriority T_SetThreadPriority
#define GetQueueStatus T_GetQueueStatus
#define RegisterWindowMessageW T_RegisterWindowMessageW
#define GetCurrentThreadId T_GetCurrentThreadId
#define PostThreadMessageW T_PostThreadMessageW
#include "../src/compiled/00/cb/global_WaitDispatchingMessages_00cb09a0.cpp"
static DWORD g_tick; static int g_waits, g_msgWaits, g_signalAt, g_priority, g_raised, g_restored, g_registered, g_posted, g_dispatched, g_windowMessages, g_oldOnes;
static DWORD g_queue, g_count, g_wake, g_timeOut, g_msgResult; static const WCHAR* g_name; static UINT g_postedMessage;
extern "C" {
DWORD WINAPI GetTickCount() { return g_tick += 3; }
DWORD WINAPI WaitForMultipleObjects(DWORD count, const HANDLE*, BOOL all, DWORD time) { ++g_waits; g_count = count; return !all && time == 0 && g_waits == g_signalAt ? 0 : 258; }
DWORD WINAPI MsgWaitForMultipleObjects(DWORD count, const HANDLE*, BOOL, DWORD time, DWORD wake) { ++g_msgWaits; g_wake = wake; g_timeOut = time; return g_msgResult == 1000 ? count : g_msgResult; }
BOOL WINAPI PeekMessageW(MSG* message, HWND window, UINT low, UINT high, UINT remove)
{
    if (window == (HWND)-1) return low == 0xC123 && high == low && remove == 1 && g_oldOnes-- > 0;
    if (window != 0) { message->message = low; return remove == 1 && g_windowMessages-- > 0; }
    return 0;
}
LONG WINAPI DispatchMessageW(const MSG*) { ++g_dispatched; return 0; }
HANDLE WINAPI GetCurrentThread() { return (HANDLE)-2; }
int WINAPI GetThreadPriority(HANDLE) { return g_priority; }
BOOL WINAPI SetThreadPriority(HANDLE, int priority) { if (priority == 2) ++g_raised; else if (priority == g_priority) ++g_restored; return 1; }
DWORD WINAPI GetQueueStatus(UINT) { return g_queue; }
UINT WINAPI RegisterWindowMessageW(const WCHAR* name) { ++g_registered; g_name = name; return 0xC123; }
DWORD WINAPI GetCurrentThreadId() { return 7; }
BOOL WINAPI PostThreadMessageW(DWORD thread, UINT message, WPARAM, LPARAM) { if (thread == 7) { ++g_posted; g_postedMessage = message; } return 1; }
}
static void Reset(int signalAt) { g_waits = g_msgWaits = g_raised = g_restored = g_posted = g_dispatched = 0; g_signalAt = signalAt; g_msgResult = 1000; }
#define CHECK(x) if (!(x)) { std::printf("00cb09a0 FAIL: %s\n", #x); return 1; }
int main()
{
    HANDLE object = (HANDLE)3, notify = (HANDLE)4; HWND window = (HWND)9;
    Reset(1); CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_count == 1 && g_msgWaits == 0 && g_raised == 0 && g_posted == 0 && g_registered == 0);
    Reset(3); g_queue = 0; g_windowMessages = 2;                                         // two rounds over messages, nothing left in the queue
    CHECK(WaitDispatchingMessages(object, INFINITE, window, 0x400, notify) == 0 && g_count == 2 && g_msgWaits == 2 && g_wake == 0x48 && g_timeOut == 10);
    CHECK(g_dispatched == 2 && g_raised == 1 && g_restored == 1 && g_posted == 0 && g_registered == 0);
    Reset(2); g_queue = 0x00080000; g_oldOnes = 2;                                       // a posted message is pending
    CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_wake == 0x40 && g_raised == 1 && g_restored == 1);
    CHECK(g_registered == 1 && std::wcscmp(g_name, L"AMUnblock") == 0 && g_oldOnes == -1 && g_posted == 1 && g_postedMessage == 0xC123);
    Reset(2); CHECK(WaitDispatchingMessages(object, INFINITE) == 0 && g_registered == 1 && g_posted == 1);   // registered once only
    Reset(2); CHECK(WaitDispatchingMessages(object, 50) == 0 && g_msgWaits == 1 && g_timeOut == 10);                     // never more than 10 ms in one go
    Reset(99); g_msgResult = 258; CHECK(WaitDispatchingMessages(object, 5) == 258 && g_msgWaits == 1 && g_timeOut == 5);   // the time runs out
    std::printf("00cb09a0_TEST PASS\n");
    return 0;
}
