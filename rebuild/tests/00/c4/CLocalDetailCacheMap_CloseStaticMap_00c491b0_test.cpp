// Behaviour test for 0x00C491B0: the sample block is freed and the pointer cleared; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CLocalDetailCacheMap_CloseStaticMap_00c491b0.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
static void* g_freed = 0;
void __cdecl operator delete[](void* block) { g_freed = block; }
int main()
{
    int ok = 1;
    CCodaFrame* frame = (CCodaFrame*)Zeroed(sizeof(CCodaFrame)); short samples[2]; frame->m_pData = samples;
    frame->~CCodaFrame();
    if (g_freed != samples || frame->m_pData != 0) ok = 0;
    std::printf(ok ? "00c491b0_TEST PASS\n" : "00c491b0_TEST FAIL\n");
    return ok ? 0 : 1;
}
