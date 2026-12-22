// Behaviour test for 0x00C49FE0: the write index minus the count, wrapped by the capacity; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CAIStateGroupHoverHornetQueen_HoverHornetQueenGetNextCirclePointg_00c49fe0.cpp"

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
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
int main()
{
    int ok = 1;
    PKCStaticQueue<CCodaFrame*> ring(100); ring.m_writeIndex = 10; ring.m_used = 5;
    if (ring.OldestIndex() != 5) ok = 0;
    ring.m_writeIndex = 3;
    if (ring.OldestIndex() != 98) ok = 0;
    ring.m_used = 3;
    if (ring.OldestIndex() != 0) ok = 0;
    std::printf(ok ? "HOVERHORNET_QUEEN_CIRCLE_OK\n" : "00c49fe0_TEST FAIL\n");
    return ok ? 0 : 1;
}
