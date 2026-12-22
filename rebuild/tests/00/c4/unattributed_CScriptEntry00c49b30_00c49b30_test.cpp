// Behaviour test for 0x00C49B30: the queue is kept, the semaphore starts at 0 out of the capacity; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/unattributed_CScriptEntry00c49b30_00c49b30.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
int main()
{
    int ok = 1;
    {
        PKCQueue<CCodaFrame*>* queue = (PKCQueue<CCodaFrame*>*)&ok;
        PKCMailbox<CCodaFrame*> box(queue, 12);
        if (box.m_pQueue != queue || g_initial != 0 || g_maximum != 12) ok = 0;
    }
    if (g_closed != 1 || g_sections != 1 || sizeof(PKCMailbox<CCodaFrame*>) != 0x20) ok = 0;
    std::printf(ok ? "00c49b30_TEST PASS\n" : "00c49b30_TEST FAIL\n");
    return ok ? 0 : 1;
}
