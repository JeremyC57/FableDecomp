// Behaviour test for 0x00C49F10: the item at the oldest index is returned and counted off; an empty ring is traced; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/PKCStaticQueueCUnprovenStaticQueueWord00C49E30_Take_00c49f10.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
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
template<class T> PKCStaticQueue<T>::PKCStaticQueue(long capacity) : m_capacity(capacity), m_pSlots(0), m_used(0), m_writeIndex(0) { }
template<class T> PKCStaticQueue<T>::~PKCStaticQueue() { }
template<class T> long PKCStaticQueue<T>::Push(const T*) { return 0; }
template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return 0; }
template<class T> long PKCStaticQueue<T>::IsFull() { return 0; }
int main()
{
    int ok = 1;
    CCodaFrame* slots[3]; slots[0] = (CCodaFrame*)&slots[0]; slots[1] = (CCodaFrame*)&slots[1]; slots[2] = 0;
    PKCStaticQueue<CCodaFrame*> ring(3); ring.m_pSlots = slots; ring.m_used = 2; ring.m_writeIndex = 0;      // the oldest of two is slot 1
    if (ring.Pop() != slots[1] || ring.m_used != 1 || g_breaks != 0) ok = 0;
    ring.m_writeIndex = 1;
    if (ring.Pop() != slots[0] || ring.m_used != 0 || g_breaks != 0) ok = 0;
    ring.Pop();
    if (g_breaks != 1 || std::strcmp(g_said, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(67) : Nothing in this queue - you should have checked first!\n") != 0) ok = 0;
    std::printf(ok ? "00c49f10_TEST PASS\n" : "00c49f10_TEST FAIL\n");
    return ok ? 0 : 1;
}
