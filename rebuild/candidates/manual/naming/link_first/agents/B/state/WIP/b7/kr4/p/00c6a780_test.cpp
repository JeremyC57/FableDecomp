// Behaviour test for 0x00C6A780 CFloatReverbDspEngine::~CFloatReverbDspEngine -- the steps of Destroy, then the parts in reverse order and the base; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CReverbProcessor_CReverbProcessor_00c6a780.cpp"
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
static void Fill(CFloatReverbDspEngine* r)            // as after Create: component memory, three settings blocks, created
{ r->m_pvData = g_heap[0]; r->m_pvParams = g_heap[1]; r->m_pvParamsNew = g_heap[1] + 8; r->m_pvParamsIncoming = g_heap[1] + 16; r->m_bCreated = true; }

int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    CFloatReverbDspEngine* r = new (raw) CFloatReverbDspEngine; Fill(r); g_n = 0;
    r->CFloatReverbDspEngine::~CFloatReverbDspEngine();
    static const int want[] = { -605, -585, -565, -545, -525, -505, -481, -445, -429, -405, -389, -369, -349, -329, -325, -277, -273, -237, -233, -197, -193, -157, -153, -149, -129, -109, -1 };
    bool ok = Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_released[0] == g_heap[0] && g_released[1] == g_heap[1]
          && g_diffuserReleases == 1 && g_freesAtRelease == 2 && g_diffusers == 0 && g_frees == 0;
    r = new (raw) CFloatReverbDspEngine; g_n = 0;         // nothing created: nothing to free
    r->CFloatReverbDspEngine::~CFloatReverbDspEngine();
    ok = ok && Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_diffuserReleases == 2;
    std::printf(ok ? "00c6a780_TEST PASS\n" : "00c6a780_TEST FAIL\n");
    return ok ? 0 : 1;
}
