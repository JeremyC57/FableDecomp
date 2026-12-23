// Behaviour test for 0x00C6A650 CFloatReverbDspEngine::CFloatReverbDspEngine -- the parts in layout order, 48 kHz with two outputs, nothing created yet, 0x234 bytes of settings; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CReverbProcessor_CReverbProcessor_00c6a650.cpp"
#include "../src/compiled/00/c7/CVtable012bf0c8_CVtable012bf0c8_00c77440.cpp"      // CReverbDspEngine, the base class
#undef private
#undef protected
// Every part of the reverb has the base CReverbDspProcessor: its constructor and destructor note at which offset of the object they run (a destructor as -1 - offset).
static char* g_origin = 0; static int g_log[64]; static int g_n = 0;
static void Note(const void* p, bool gone) { int at = (int)((const char*)p - g_origin); if (g_n < 64) g_log[g_n++] = gone ? -1 - at : at; }
CReverbDspProcessor::CReverbDspProcessor() { Note(this, false); }
CReverbDspProcessor::~CReverbDspProcessor() { Note(this, true); }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
static bool Logged(const int* want, int count) { return g_n == count && std::memcmp(g_log, want, count * sizeof(int)) == 0; }
static int g_frees = 0; static void* g_freed = 0;
void operator delete(void* p) { ++g_frees; g_freed = p; }        // storage comes from the tests, so nothing is given back
// The heap: a fixed store; every block and every release is noted.
static double g_heap[2][1024]; static int g_mallocs = 0, g_codaFrees = 0, g_failFrom = 1000; static unsigned int g_sizes[8]; static void* g_released[8];
extern "C" void* __cdecl CodaMalloc(unsigned int size)
{
    if (g_mallocs >= g_failFrom) return 0;
    g_sizes[g_mallocs & 7] = size; char* p = (char*)g_heap[g_mallocs++ & 1] + 8;
    std::memset(p, 0xab, size); return p;
}
static void* g_watched = 0; static void* g_table = 0;    // the class table of a watched object at the time of a release
extern "C" void __cdecl CodaFree(void* p) { g_released[g_codaFrees++ & 7] = p; if (g_watched) g_table = *(void**)g_watched; }
// The mixer: only the call of Type counts here.
static int g_types = 0;
CReverbFns::eReverbType CReverbFns::Type() { ++g_types; return eReverb_Float; }
void CReverbFns::ScaleSamples(float*, const float, const unsigned int) { }
void CReverbFns::ScaleSamples(float*, const float*, const float, const unsigned int) { }
void CReverbFns::ScaleSamples(float*, float, float, unsigned int) { }
void CReverbFns::ScaleSamples(float*, const float*, float, float, unsigned int) { }
void CReverbFns::AddSamples(float*, const float*, const unsigned int) { }
void CReverbFns::ScaleAddSamples(float*, const float*, float, const unsigned int) { }
void CReverbFns::ScaleAddSamples(float*, const float*, float, const float, const unsigned int) { }
void CReverbFns::ApplyFilterOrder2(float*, const float*, const float*, const float*, float*, const unsigned int) { }
CFloatAllpassSection::~CFloatAllpassSection() { }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { return false; }
void CFloatReverbDspEngine::Clear() { }
static int g_diffusers = 0, g_diffuserReleases = 0, g_freesAtRelease = 0;
CFloatDiffuser::CFloatDiffuser() { Note(this, false); ++g_diffusers; }
CFloatDiffuser::~CFloatDiffuser() { Note(this, true); --g_diffusers; }
void CFloatDiffuser::Release() { ++g_diffuserReleases; g_freesAtRelease = g_codaFrees; }
CFloatLongReverb::CFloatLongReverb() { }
static int g_builds = 0; static void* g_builtAt[2];
void CFloatReverbDspEngine::CreateComponents(CFloatReverbConstants* constants, void* memory, int* bytes)
{ g_builtAt[g_builds++ & 1] = memory; if (constants->m_uiNumOutputs != m_ReverbConstants.m_uiNumOutputs) g_builds = 99; m_iFaderToken = 42; *bytes = 32; }

#define OFF(m) ((char*)&r->m - (char*)r)
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw); g_origin = (char*)raw;
    CFloatReverbDspEngine* r = new (raw) CFloatReverbDspEngine;
    static const int want[] = { 0, 108, 128, 148, 152, 156, 192, 196, 232, 236, 272, 276, 324, 328, 348, 368, 388, 404, 428, 444, 480, 504, 524, 544, 564, 584, 604 };
    bool ok = Logged(want, sizeof want / sizeof want[0]) && r->m_ReverbConstants.m_uiNumOutputs == 2 && r->m_ReverbConstants.m_uiSamplesPerSecond == 48000
          && r->m_ReverbConstants.m_uiMaxReflectionsInputSamples == 0 && r->m_ReverbConstants.m_uiMaxModulationSamples == 0
          && r->m_uiSizeOfParams == 0x234 && !r->m_bCreated && !r->m_bOldInputValid && r->m_pvData == 0 && r->m_pvStaticData == 0
          && r->m_pvParams == 0 && r->m_pvParamsNew == 0 && r->m_pvParamsIncoming == 0 && !r->m_bIsFading && !r->m_bIncomingParameters && g_mallocs == 0
          && sizeof(CFloatReverbDspEngine) == 0x298 && OFF(m_ReverbConstants) == 0x28 && OFF(m_inputFilterLowPass) == 0x6c && OFF(m_ShortReverb) == 0x94 && OFF(m_LongReverb) == 0x144
          && OFF(m_Pitch) == 0x1e0 && OFF(m_reflection) == 0x1f8 && OFF(m_echo) == 0x248 && OFF(m_diffuser) == 0x25c && OFF(m_pvData) == 0x280
          && OFF(m_bOldInputValid) == 0x28c && OFF(m_bCreated) == 0x294;
    std::printf(ok ? "00c6a650_TEST PASS\n" : "00c6a650_TEST FAIL\n");
    return ok ? 0 : 1;
}
