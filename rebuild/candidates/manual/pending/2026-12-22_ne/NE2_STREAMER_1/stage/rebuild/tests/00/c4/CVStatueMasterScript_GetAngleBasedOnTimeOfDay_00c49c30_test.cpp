// Behaviour test for 0x00C49C30: the queue is counted under the mailbox lock; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CVStatueMasterScript_GetAngleBasedOnTimeOfDay_00c49c30.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static int g_held = 0, g_locks = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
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
    CQueue queue; queue.m_items = 7;
    PKCMailbox<CCodaFrame*>* box = (PKCMailbox<CCodaFrame*>*)Zeroed(sizeof(PKCMailbox<CCodaFrame*>)); box->m_pQueue = &queue;
    if (box->GetCount() != 7 || g_section != &box->m_lock || g_locks != 1 || g_held != 0 || queue.m_lockedCalls != 1) ok = 0;
    std::printf(ok ? "00c49c30_TEST PASS\n" : "00c49c30_TEST FAIL\n");
    return ok ? 0 : 1;
}
