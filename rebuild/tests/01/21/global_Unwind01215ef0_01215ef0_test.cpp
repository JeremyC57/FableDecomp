// Behaviour test for 0x01215EF0 the unwind funclet of PKCStaticQueue<unsigned long>::Pop; the parent is run, the funclet itself only when the trace throws, linked with the row object.
#include <cstdio>
#include <cstring>
#include "libpk/PKCStaticQueue.h"
extern char* _afxPchNil; char _nil[] = ""; char* _afxPchNil = _nil;
typedef void (__fastcall* PFNASSERTHOOK)(const char*); extern PFNASSERTHOOK g_pfnAssertHook; PFNASSERTHOOK g_pfnAssertHook = 0;
class CString { public: char* m_pchData; ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); };   // stubs
struct CDebugBreak { CDebugBreak(); };
static char g_text[256]; static int g_logged = 0, g_dtors = 0, g_breaks = 0; static bool g_order = true;
CString& CString::operator<<(const char* text) { if (m_pchData == _afxPchNil) g_text[0] = 0; strcat(g_text, text); m_pchData = g_text; return *this; }
CString& CString::operator<<(long value) { char number[16]; sprintf(number, "%ld", value); return *this << number; }
CString::~CString() { ++g_dtors; }
CDebugBreak::CDebugBreak() { g_order &= ++g_breaks == g_dtors; }
static void __fastcall Log(const char* text) { ++g_logged; g_order &= strcmp(text, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(67) : Nothing in this queue - you should have checked first!\n") == 0; }
struct SQueue { void* Table; unsigned long Capacity; unsigned long* Slots; unsigned long Used, Write; };   // the words of the queue
static unsigned long Pop(SQueue& q) { return ((PKCStaticQueue<unsigned long>*)&q)->PKCStaticQueue<unsigned long>::Pop(); }

int main()
{
    unsigned long slot[3] = { 100, 101, 102 }; SQueue q = { 0, 3, slot, 2, 1 };
    g_pfnAssertHook = Log;
    bool ok = Pop(q) == 102 && q.Used == 1 && q.Write == 1 && Pop(q) == 100 && q.Used == 0 && g_logged == 0 && g_dtors == 0 && g_breaks == 0;
    ok &= Pop(q) == 101 && g_logged == 1 && g_dtors == 1 && g_breaks == 1 && g_order;     // empty: traced, and read all the same
    g_pfnAssertHook = 0; q.Used = 0; Pop(q);
    ok &= g_logged == 1 && g_dtors == 2 && g_breaks == 2 && g_order && slot[0] == 100 && slot[1] == 101 && slot[2] == 102;
    std::printf(ok ? "01215ef0_TEST PASS\n" : "01215ef0_TEST FAIL\n");
    return ok ? 0 : 1;
}
