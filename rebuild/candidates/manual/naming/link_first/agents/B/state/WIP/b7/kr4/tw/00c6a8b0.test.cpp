// Behaviour test for 0x00C6A8B0 CFloatReverbDspEngine::Create -- unchanged constants keep what stands; else release, take the constants, settings buffers, size pass, aligned memory, build pass; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/NScriptCQGuildTrainingSkillScript_BeginScript_00c6a8b0.cpp"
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

int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    CFloatReverbDspEngine* s = new (raw) CFloatReverbDspEngine;
    CFloatReverbConstants c; c.m_uiNumOutputs = 1; c.m_uiSamplesPerSecond = 2; c.m_uiMaxReflectionsInputSamples = 3; c.m_uiMaxShortReverbInputSamples = 4;
    c.m_uiMaxLongReverbInputSamples = 5; c.m_uiMaxModulationSamples = 6;
    for (int i = 0; i < 4; ++i) c.m_ShortRvbConstants[i].uiBufferLength = 7 + i;
    s->m_uiNumComponents = 0;
    if (!s->Create(&c) || !s->m_bCreated || s->m_iFaderToken != -1 || s->m_uiNumComponents != 42 || g_builds != 2 || g_types != 1) return 1;
    if (s->m_ReverbConstants.m_ShortRvbConstants[3].uiBufferLength != 10 || s->m_ReverbConstants.m_uiSamplesPerSecond != 2 || s->m_ReverbConstants.m_uiMaxModulationSamples != 6) return 1;
    if (g_mallocs != 2 || g_sizes[0] != 3 * 0x234 || g_sizes[1] != 47 || g_codaFrees != 0 || g_diffuserReleases != 1) return 1;
    if (g_builtAt[0] != 0 || g_builtAt[1] != s->m_pvStaticData || ((unsigned int)s->m_pvStaticData & 15) || (char*)s->m_pvStaticData - (char*)s->m_pvData > 15 || s->m_pvStaticData < s->m_pvData) return 1;
    CReverbDspProcessor::m_iDSP_ResourceCount = 1; c.m_ShortRvbConstants[3].uiBufferLength = 11;      // same main constants: nothing happens, whatever the short reverb's say
    if (!s->Create(&c) || g_builds != 2 || g_mallocs != 2 || s->m_ReverbConstants.m_ShortRvbConstants[3].uiBufferLength != 10) return 2;
    unsigned int* fields[6] = { &c.m_uiNumOutputs, &c.m_uiSamplesPerSecond, &c.m_uiMaxReflectionsInputSamples, &c.m_uiMaxShortReverbInputSamples, &c.m_uiMaxLongReverbInputSamples, &c.m_uiMaxModulationSamples };
    for (int f = 0; f < 6; ++f) { *fields[f] += 100; int before = g_builds; if (!s->Create(&c) || g_builds != before + 2 || !s->m_bCreated) return 5; }   // each of the six counts
    int frees = g_codaFrees, builds = g_builds; void* data = s->m_pvData;
    c.m_uiNumOutputs = 12; g_failFrom = g_mallocs;        // no settings buffers: the component memory is gone, nothing is built
    if (s->Create(&c) || s->m_bCreated || g_codaFrees != frees + 2 || g_released[frees & 7] != data || s->m_pvData || g_builds != builds) return 3;
    g_failFrom = g_mallocs + 1; CReverbDspProcessor::m_iDSP_ResourceCount = 0;   // settings buffers, but no component memory: the size pass alone
    if (s->Create(&c) || s->m_bCreated || s->m_pvData || g_builds != builds + 1) return 4;
    std::puts("00c6a8b0_TEST PASS");
    return 0;
}
