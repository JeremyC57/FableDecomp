// Behaviour test for 0x00C49FF0: one wait, then the oldest item is taken under the lock; an empty queue is traced; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/unattributed_GetResult00c49ff0_00c49ff0.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static int g_held = 0, g_locks = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
static char g_empty[1] = { 0 }; char* _afxPchNil = g_empty;
static char g_text[256]; static char g_said[256]; static int g_breaks = 0;
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { if (m_pchData == _afxPchNil) { g_text[0] = 0; m_pchData = g_text; } std::strcat(g_text, text); return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_text + std::strlen(g_text), "%ld", value); return *this; }
CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Said(const char* text) { std::strcpy(g_said, text); }
PFNASSERTHOOK g_pfnAssertHook = Said;
class CQueue : public PKCQueue<CCodaFrame*> {              // the queue behind the mailbox: records its calls
public:
    unsigned long m_items; long m_full; CCodaFrame* m_last; int m_pops, m_pushes, m_lockedCalls;
    CQueue() : m_items(0), m_full(0), m_last(0), m_pops(0), m_pushes(0), m_lockedCalls(0) { }
    virtual CCodaFrame* Pop() { ++m_pops; m_lockedCalls += g_held; return m_last; }
    virtual long Push(CCodaFrame* const* item) { ++m_pushes; m_lockedCalls += g_held; m_last = *item; return 1; }
    virtual unsigned long GetCount() { m_lockedCalls += g_held; return m_items; }
    virtual long IsFull() { m_lockedCalls += g_held; return m_full; }
};
int main()
{
    int ok = 1;
    CQueue queue; queue.m_items = 1; queue.m_last = (CCodaFrame*)&queue;
    PKCMailbox<CCodaFrame*>* box = (PKCMailbox<CCodaFrame*>*)Zeroed(sizeof(PKCMailbox<CCodaFrame*>)); box->m_pQueue = &queue;
    if (box->Receive() != queue.m_last || g_waits != 1 || queue.m_pops != 1 || g_breaks != 0 || g_held != 0 || g_section != &box->m_lock || queue.m_lockedCalls != 2) ok = 0;
    queue.m_items = 0;
    if (box->Receive() != queue.m_last || g_waits != 2 || queue.m_pops != 2 || g_breaks != 1) ok = 0;
    if (std::strcmp(g_said, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\n") != 0) ok = 0;
    std::printf(ok ? "00c49ff0_TEST PASS\n" : "00c49ff0_TEST FAIL\n");
    return ok ? 0 : 1;
}
