// Behaviour test for 0x00C49AF0: the slots are freed once; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/PKCStaticQueue_PKCStaticQueue_00c49af0.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static long g_initial = -1, g_maximum = -1; static int g_waits = 0, g_signals = 0, g_closed = 0;
PKCSemaphore::PKCSemaphore(long initialCount, long maximumCount) { g_initial = initialCount; g_maximum = maximumCount; m_hSemaphore = this; }
PKCSemaphore::~PKCSemaphore() { ++g_closed; }
void PKCSemaphore::Wait() { ++g_waits; }
void PKCSemaphore::Release() { ++g_signals; }
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> T PKCStaticQueue<T>::Pop() { return T(); }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
static void* g_freed = 0; static int g_frees = 0;
void __cdecl operator delete[](void* block) { g_freed = block; ++g_frees; }
int main()
{
    int ok = 1;
    int block = 0;
    {
        PKCStaticQueue<CCodaFrame*> ring(8); ring.m_pSlots = (CCodaFrame**)&block;
    }
    if (g_frees != 1 || g_freed != &block) ok = 0;
    std::printf(ok ? "00c49af0_TEST PASS\n" : "00c49af0_TEST FAIL\n");
    return ok ? 0 : 1;
}
