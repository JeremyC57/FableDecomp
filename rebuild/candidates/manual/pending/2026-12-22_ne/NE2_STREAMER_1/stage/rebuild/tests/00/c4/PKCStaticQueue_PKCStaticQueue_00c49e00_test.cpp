// Behaviour test for 0x00C49E00: the capacity is kept, that many slots are allocated, count and write index start at 0; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/PKCStaticQueue_PKCStaticQueue_00c49e00.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { }
template<class T> T PKCStaticQueue<T>::Pop() { return T(); }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
static unsigned int g_bytes = 0;
void* __cdecl operator new[](unsigned int size) { g_bytes = size; return std::malloc(size); }
int main()
{
    int ok = 1;
    PKCStaticQueue<CCodaFrame*> ring(8);
    if (g_bytes != 32 || ring.m_capacity != 8 || ring.m_pSlots == 0 || ring.m_used != 0 || ring.m_writeIndex != 0 || sizeof(ring) != 0x14) ok = 0;
    std::free(ring.m_pSlots);
    std::printf(ok ? "00c49e00_TEST PASS\n" : "00c49e00_TEST FAIL\n");
    return ok ? 0 : 1;
}
