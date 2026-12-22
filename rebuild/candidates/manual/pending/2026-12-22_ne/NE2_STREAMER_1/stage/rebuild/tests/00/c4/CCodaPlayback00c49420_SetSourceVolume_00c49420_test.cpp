// Behaviour test for 0x00C49420: the volume goes to the source, under the sound lock; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CCodaPlayback00c49420_SetSourceVolume_00c49420.cpp"

static void* Zeroed(unsigned long size) { return std::calloc(1, size); }   // no constructor: the members are set by hand
PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static int g_held = 0, g_locks = 0; static PKCCriticalSection* g_section = 0;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) { ++g_held; ++g_locks; g_section = section; }
PKCProtectionInstance::~PKCProtectionInstance() { --g_held; }
PKCCriticalSection g_soundLock;
static void* g_source = 0; static float g_volume = 0.0f; static int g_calls = 0, g_lockedCalls = 0;
extern "C" void __stdcall CODA_SetSourceVolume(void* source, float volume) { ++g_calls; g_source = source; g_volume = volume; g_lockedCalls += g_held; }
int main()
{
    int ok = 1;
    CCodaFrameStreamer* streamer = (CCodaFrameStreamer*)Zeroed(sizeof(CCodaFrameStreamer));
    streamer->m_pSource = &ok;
    streamer->CCodaFrameStreamer::SetSourceVolume(0.5f);
    if (g_calls != 1 || g_source != &ok || g_volume != 0.5f || g_lockedCalls != 1 || g_locks != 1 || g_held != 0 || g_section != &g_soundLock) ok = 0;
    std::printf(ok ? "00c49420_TEST PASS\n" : "00c49420_TEST FAIL\n");
    return ok ? 0 : 1;
}
