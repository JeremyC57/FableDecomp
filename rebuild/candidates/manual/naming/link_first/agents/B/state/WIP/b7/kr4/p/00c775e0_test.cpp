// Behaviour test for 0x00C775E0 CReverbDspEngine::CreateParameterBuffers -- frees the old block, takes three zeroed buffers in one, and gives false without memory; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CMixerStream_AllocatePlanes_00c775e0.cpp"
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
    std::memset(g_heap, 0x5a, sizeof g_heap);
    CTestEngine s; s.m_uiSizeOfParams = 7;
    bool ok = s.CreateParameterBuffers() && g_mallocs == 1 && g_codaFrees == 0 && g_sizes[0] == 21
        && s.m_pvParamsNew == (char*)s.m_pvParams + 7 && s.m_pvParamsIncoming == (char*)s.m_pvParams + 14;
    for (int i = 0; i < 21; i++) if (((char*)s.m_pvParams)[i] != 0) ok = false;
    ok = ok && ((char*)s.m_pvParams)[21] == 0x5a;        // nothing after the block is written
    void* old = s.m_pvParams; s.m_uiSizeOfParams = 5;
    ok = ok && s.CreateParameterBuffers() && g_codaFrees == 1 && g_released[0] == old && g_mallocs == 2 && g_sizes[1] == 15 && s.m_pvParamsIncoming == (char*)s.m_pvParams + 10;
    g_failFrom = 0;
    ok = ok && !s.CreateParameterBuffers() && g_codaFrees == 2 && s.m_pvParams == 0 && s.m_pvParamsNew == 0 && s.m_pvParamsIncoming == 0;
    std::printf(ok ? "00c775e0_TEST PASS\n" : "00c775e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
