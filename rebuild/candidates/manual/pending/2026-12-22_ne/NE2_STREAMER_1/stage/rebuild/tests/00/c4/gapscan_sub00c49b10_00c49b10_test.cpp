// Behaviour test for 0x00C49B10: the count is returned; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/gapscan_sub00c49b10_00c49b10.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { }
template<class T> T PKCStaticQueue<T>::Pop() { return T(); }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
int main()
{
    int ok = 1;
    PKCStaticQueue<CCodaFrame*> ring(2);
    if (ring.GetCount() != 0) ok = 0;
    ring.m_used = 0x80000001ul; if (ring.GetCount() != 0x80000001ul) ok = 0;
    std::printf(ok ? "PASS_00c49b10\n" : "00c49b10_TEST FAIL\n");
    return ok ? 0 : 1;
}
