// Behaviour test for 0x00C774F0 CReverbDspEngine::Process -- incoming settings start a fade of 0x200 samples for each component; the answer of ProcessReverb is handed on; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CVtable012bf0c8_CommitAndProcess00c774f0_00c774f0.cpp"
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
    char target[4] = { 0, 0, 0, 0 }, pending[4] = { 1, 2, 3, 4 }; int input = 0; void* outputs[2] = { 0, 0 };
    CTestEngine e; e.m_pvParamsNew = target; e.m_pvParamsIncoming = pending; e.m_uiSizeOfParams = 4; e.m_uiNumComponents = 2; e.m_bIncomingParameters = true;
    bool ok = e.Process(&input, true, outputs, 128) && std::memcmp(target, pending, 4) == 0 && !e.m_bIncomingParameters && e.m_bIsFading && e.m_iSamplesToFade == 0x200 - 128 && e.m_iFaderToken == 0;
    ok = ok && e.m_pvInput == &input && e.m_bActive && e.m_ppvOutputs == outputs;
    pending[0] = 9; e.m_bIncomingParameters = true;      // new settings during a fade wait for its end
    for (int i = 0; i < 3; ++i) e.Process(&input, false, outputs, 128);       // the counter reaches 0: next component, 0x200 samples again
    ok = ok && e.m_iFaderToken == 1 && e.m_iSamplesToFade == 0x200 && e.m_bIsFading && !e.m_bActive && target[0] == 1 && e.m_bIncomingParameters;
    e.m_bAnswer = false;
    for (int i = 0; i < 4; ++i) if (e.Process(&input, true, outputs, 128)) ok = false;       // both components done: the fade is over
    ok = ok && !e.m_bIsFading && e.m_iFaderToken == -1 && e.m_iSamplesToFade == -1 && e.m_iProcessed == 8 * 128 && target[0] == 1;
    e.Process(&input, true, outputs, 128);               // now the waiting settings are taken
    ok = ok && e.m_bIsFading && target[0] == 9 && !e.m_bIncomingParameters;
    std::printf(ok ? "00c774f0_TEST PASS\n" : "00c774f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
