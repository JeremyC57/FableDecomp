// Behaviour of CCodaPlayback::SetVolume (0x00C27620): the row's own source scales the volume of a source that is not 3D by the master volume and sets it under the sound lock.
#include <cstdio>
#include <cstdlib>
#define private public
#define protected public
#include "../src/compiled/00/c2/CCodaPlayback_SetVolume_00c27620.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
PKCCriticalSection::PKCCriticalSection() { }
PKCCriticalSection::~PKCCriticalSection() { }
static int g_held = 0, g_locks = 0, g_lockedCalls = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
PKCCriticalSection g_soundLock;
static void* g_source = 0; static float g_gain = 0.0f; static int g_calls = 0;
extern "C" void __stdcall CODA_SourceSetGain(CHANDLE source, float gain) { ++g_calls; g_source = source; g_gain = gain; g_lockedCalls += g_held; }
int main()
{
    CCodaPlayback* playback = (CCodaPlayback*)std::calloc(1, sizeof(CCodaPlayback)); static CPanel panel; panel.m_masterVolume = 0.5f; int source;
    playback->m_pSource = &source; playback->m_b3D = false;
    playback->CCodaPlayback::SetVolume(&panel, 0.75f);
    int ok = g_calls == 1 && g_source == &source && g_gain == 0.375f;
    playback->m_b3D = true;
    playback->CCodaPlayback::SetVolume(&panel, 0.75f);
    ok = ok && g_calls == 2 && g_gain == 0.75f && g_lockedCalls == 2 && g_locks == 2 && g_held == 0 && g_section == &g_soundLock;
    std::printf(ok ? "00c27620_TEST PASS\n" : "00c27620_TEST FAIL\n");
    return ok ? 0 : 1;
}
