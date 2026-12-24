// Behaviour of CCodaPlayback::Update (0x00C276B0) on the row's own source: the started flag, the count of the passes, and the last pass that plays without looping.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c2/CCodaPlayback_Update_00c276b0.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
static int g_held = 0, g_locks = 0, g_lockedCalls = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
PKCCriticalSection g_soundLock;
static void* g_source = 0; static unsigned long g_position = 0; static int g_plays = 0; static long g_looping = 9;
extern "C" unsigned long __stdcall CODA_GetSourcePosition(CHANDLE source) { g_source = source; g_lockedCalls += g_held; return g_position; }
extern "C" long __stdcall CODA_SourcePlay(CHANDLE source, long looping) { g_source = source; g_lockedCalls += g_held; g_looping = looping; ++g_plays; return 0; }
int main()
{
    CCodaPlayback* p = (CCodaPlayback*)std::calloc(1, sizeof(CCodaPlayback)); int source;
    p->m_pSource = &source; p->m_loopsLeft = 1; p->m_loopPoint = 100; p->m_bLooping = true;
    p->Update();                                       // position 0: not started, arms (0 < 100)
    int ok = !p->m_bStarted && p->m_bArmed == 1 && g_source == &source;
    g_position = 50; p->Update();                      // still below the loop point
    ok = ok && p->m_bStarted && p->m_bArmed == 1 && p->m_loopsLeft == 1;
    g_position = 150; p->Update();                     // first pass done: count down, disarm
    ok = ok && p->m_bArmed == 0 && p->m_loopsLeft == 0 && g_plays == 0;
    g_position = 160; p->Update();                     // disarmed and above: nothing
    ok = ok && p->m_bArmed == 0 && g_plays == 0;
    g_position = 10; p->Update();                      // wrapped: arms again
    ok = ok && p->m_bArmed == 1;
    g_position = 120; p->Update();                     // last pass done: play on without looping
    ok = ok && g_plays == 1 && g_looping == 0 && p->m_bArmed == 0 && p->m_loopsLeft == 0;
    p->m_loopsLeft = -1; p->m_bArmed = 1; g_position = 130; p->Update();   // forever: no count, no call
    ok = ok && p->m_loopsLeft == -1 && p->m_bArmed == 0 && g_plays == 1;
    p->m_bLooping = false; p->m_bArmed = 0; g_position = 5; p->Update();   // not looping: never arms
    ok = ok && p->m_bArmed == 0 && g_locks == 8 && g_held == 0 && g_lockedCalls == 9 && g_section == &g_soundLock;
    std::printf(ok ? "00c276b0_TEST PASS\n" : "00c276b0_TEST FAIL\n");
    return ok ? 0 : 1;
}
