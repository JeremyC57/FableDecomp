// Behaviour of CCodaPlayback::ResetPlayback (0x00C279E0): the row's own source clears the loop count and releases the envelopes at time 0 under the sound lock.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c2/CQueueOwner00c279e0_Flush_00c279e0.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
static int g_held = 0, g_locks = 0, g_lockedCalls = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
PKCCriticalSection g_soundLock;
static void* g_source = 0; static __int64 g_time = 1; static int g_calls = 0;
extern "C" void __stdcall CODA_SourceReleaseEnvelopes(CHANDLE source, __int64 time) { ++g_calls; g_source = source; g_time = time; g_lockedCalls += g_held; }
int main()
{
    CCodaPlayback* playback = (CCodaPlayback*)std::calloc(1, sizeof(CCodaPlayback)); int source;
    playback->m_pSource = &source; playback->m_loopsLeft = 9; playback->m_bLooping = true;
    playback->CCodaPlayback::ResetPlayback();
    int ok = g_calls == 1 && g_source == &source && g_time == 0 && playback->m_loopsLeft == 0 && playback->m_bLooping && g_lockedCalls == 1 && g_locks == 1 && g_held == 0
        && g_section == &g_soundLock;
    std::printf(ok ? "00c279e0_TEST PASS\n" : "00c279e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
