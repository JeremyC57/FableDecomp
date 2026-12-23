// Behaviour test for the mailbox's take (0x00C48860); runs the row's own code: wait, lock, take the first message; an empty queue is reported with file,
// line and text and stops, and the queue is asked all the same.
#include "../src/compiled/00/c4/unattributed_CMailboxTake00c48860_00c48860.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
static char g_steps[32], g_line[256]; static int g_sinks, g_breaks; static unsigned long g_count; static char g_empty[1]; char* _afxPchNil = g_empty; static const void* g_section;
static void Step(char c) { size_t n = std::strlen(g_steps); g_steps[n] = c; g_steps[n + 1] = 0; }
static void __fastcall Sink(const char* text) { ++g_sinks; if (text != g_line) g_sinks += 100; Step('s'); }
PFNLOGSINK_00c48860 g_pfnLogSink_0143bb2c = Sink;
CString::~CString() { Step('d'); }
CString& __fastcall CString::operator<<(const char* text) { if (m_pchData == _afxPchNil) { g_line[0] = 0; m_pchData = g_line; } std::strcat(g_line, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char number[16]; std::sprintf(number, "%ld", value); return *this << number; }
CDebugBreak::CDebugBreak() { ++g_breaks; Step('b'); }
CMessage_00c48860::~CMessage_00c48860() { }
CMessage_00c48860 IQueue_00c48860::Pop() { Step('p'); CMessage_00c48860 m; m.m_p = reinterpret_cast<void*>(0x1230 + g_count); return m; }
void IQueue_00c48860::Slot4() { Step('4'); }
unsigned long IQueue_00c48860::Count() { Step('c'); return g_count; }
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { g_section = section; Step('('); }
PKCProtectionInstance::~PKCProtectionInstance() { Step(')'); }
void PKCSemaphore::Wait() { Step('w'); }
#define CHECK(x) if (!(x)) { std::printf("00c48860 FAIL: %s\n", #x); return 1; }
int main()
{
    IQueue_00c48860 queue; long raw[sizeof(CMailbox_00c48860) / 4]; CMailbox_00c48860* box = reinterpret_cast<CMailbox_00c48860*>(raw); box->m_pQueue = &queue;
    g_count = 1; { CMessage_00c48860 m = box->Take(); CHECK(m.m_p == reinterpret_cast<void*>(0x1231)); }
    CHECK(std::strcmp(g_steps, "w(cp)") == 0 && g_section == box && g_sinks == 0 && g_breaks == 0);
    g_count = 0; g_steps[0] = 0; { CMessage_00c48860 m = box->Take(); CHECK(m.m_p == reinterpret_cast<void*>(0x1230)); }
    CHECK(std::strcmp(g_steps, "w(csdbp)") == 0 && g_sinks == 1 && g_breaks == 1);
    CHECK(std::strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\n") == 0);
    g_pfnLogSink_0143bb2c = 0; { CMessage_00c48860 m = box->Take(); } CHECK(g_sinks == 1 && g_breaks == 2);
    std::printf("00c48860_TEST PASS\n");
    return 0;
}
