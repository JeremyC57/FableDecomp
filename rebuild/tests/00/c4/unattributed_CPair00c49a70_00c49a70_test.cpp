// Behaviour test for 0x00C49A70: the semaphore goes, then the critical section; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/unattributed_CPair00c49a70_00c49a70.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0, g_before = -1;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; g_before = g_sections; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> PKCMailbox<T>::PKCMailbox(PKCQueue<T>* queue, long capacity) : m_lock(), m_pQueue(queue), m_available(0, capacity) { }
int main()
{
    int ok = 1;
    {
        PKCMailbox<CCodaFrame*> box(0, 4);
    }
    if (g_closed != 1 || g_sections != 1 || g_before != 0) ok = 0;      // no section was gone when the semaphore went
    std::printf(ok ? "00c49a70_TEST PASS\n" : "00c49a70_TEST FAIL\n");
    return ok ? 0 : 1;
}
