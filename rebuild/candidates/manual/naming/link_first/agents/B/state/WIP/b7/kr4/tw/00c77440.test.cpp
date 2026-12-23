// Behaviour test for 0x00C77440 CReverbDspEngine::CReverbDspEngine -- the base, then no settings and no fade; the fade counters are left alone; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CVtable012bf0c8_CVtable012bf0c8_00c77440.cpp"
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
class CTestEngine : public CReverbDspEngine {       // the base class is abstract: ProcessReverb counts the samples and gives a set answer
public:
    int m_iProcessed; bool m_bAnswer; void* m_pvInput; void** m_ppvOutputs; bool m_bActive;
    CTestEngine() : m_iProcessed(0), m_bAnswer(true) { }
    bool ProcessReverb(void* input, bool active, void** outputs, unsigned int count) { m_pvInput = input; m_bActive = active; m_ppvOutputs = outputs; m_iProcessed += (int)count; return m_bAnswer; }
};

int main()
{
    static double raw[sizeof(CTestEngine) / 8 + 2]; std::memset(raw, 0xaa, sizeof raw); g_origin = (char*)raw;
    CReverbDspEngine* o = new (raw) CTestEngine;
    static const int want[] = { 0 };
    bool ok = Logged(want, 1) && !o->m_pvParams && !o->m_pvParamsNew && !o->m_pvParamsIncoming && !o->m_uiSizeOfParams && !o->m_bIsFading && !o->m_bIncomingParameters
          && o->m_iFaderToken == (int)0xaaaaaaaa && o->m_iSamplesToFade == (int)0xaaaaaaaa && o->m_uiNumComponents == 0xaaaaaaaa && sizeof(CReverbDspEngine) == 0x28;
    std::printf(ok ? "00c77440_TEST PASS\n" : "00c77440_TEST FAIL\n");
    return ok ? 0 : 1;
}
