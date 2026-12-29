// Behaviour test for 0x01215E50 the unwind funclet of PKCStaticQueue<unsigned long>::Push; the parent is run, the funclet itself only when the trace throws, linked with the row object.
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
static void __fastcall Log(const char* text) { ++g_logged; g_order &= strcmp(text, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(57) : This queue is full!\n") == 0; }
struct SQueue { void* Table; unsigned long Capacity; unsigned long* Slots; unsigned long Used, Write; };   // the words of the queue
static long Push(SQueue& q, unsigned long value) { return ((PKCStaticQueue<unsigned long>*)&q)->PKCStaticQueue<unsigned long>::Push(&value); }

int main()
{
    unsigned long slot[3] = { 100, 101, 102 }; SQueue q = { 0, 3, slot, 0, 1 };
    g_pfnAssertHook = Log;
    bool ok = Push(q, 900) == 1 && slot[1] == 900 && q.Write == 2 && q.Used == 1;
    ok &= Push(q, 901) == 2 && slot[2] == 901 && q.Write == 0 && q.Used == 2 && slot[0] == 100 && g_logged == 0 && g_dtors == 0 && g_breaks == 0;
    ok &= Push(q, 902) == 3 && slot[0] == 902 && q.Write == 1 && g_logged == 0;
    Push(q, 903);                                                             // full: traced, and stored all the same
    ok &= g_logged == 1 && g_dtors == 1 && g_breaks == 1 && g_order && slot[1] == 903 && q.Write == 2;
    g_pfnAssertHook = 0; Push(q, 904);
    ok &= g_logged == 1 && g_dtors == 2 && g_breaks == 2 && g_order;
    std::printf(ok ? "01215e50_TEST PASS\n" : "01215e50_TEST FAIL\n");
    return ok ? 0 : 1;
}
