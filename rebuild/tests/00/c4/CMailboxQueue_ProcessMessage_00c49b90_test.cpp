// Behaviour test for 0x00C49B90: a full queue answers 1; else the semaphore is signalled and the item pushed under the lock; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CMailboxQueue_ProcessMessage_00c49b90.cpp"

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
    CQueue queue; CCodaFrame* frame = (CCodaFrame*)&queue;
    PKCMailbox<CCodaFrame*>* box = (PKCMailbox<CCodaFrame*>*)Zeroed(sizeof(PKCMailbox<CCodaFrame*>)); box->m_pQueue = &queue;
    if (box->Send(&frame) != 0 || g_signals != 1 || queue.m_pushes != 1 || queue.m_last != frame) ok = 0;
    if (g_section != &box->m_lock || g_locks != 1 || g_held != 0 || queue.m_lockedCalls != 2) ok = 0;
    queue.m_full = 1;
    if (box->Send(&frame) != 1 || g_signals != 1 || queue.m_pushes != 1 || g_locks != 2 || g_held != 0) ok = 0;
    std::printf(ok ? "00c49b90_TEST PASS\n" : "00c49b90_TEST FAIL\n");
    return ok ? 0 : 1;
}
