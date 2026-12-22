// Behaviour test for 0x00C49D00: the slots are freed, then the section goes; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/unattributed_SPair00c49d00_00c49d00.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static void* g_freed = 0; static int g_early = 0;
void __cdecl operator delete[](void* block) { g_freed = block; g_early = g_sections == 0; }
int main()
{
    int ok = 1;
    CLockedRingBuffer* ring = (CLockedRingBuffer*)Zeroed(sizeof(CLockedRingBuffer)); ring->m_pSlots = (CCodaFrame**)&ok;
    ring->~CLockedRingBuffer();
    if (g_freed != &ok || g_early != 1 || g_sections != 1) ok = 0;
    std::printf(ok ? "00c49d00_TEST PASS\n" : "00c49d00_TEST FAIL\n");
    return ok ? 0 : 1;
}
