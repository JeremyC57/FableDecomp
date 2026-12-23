// Behaviour test for 0x00C69870 CFloatReverbConstants::~CFloatReverbConstants -- only the base destructor runs: the object ends with the class table of CReverbConstants, its values stand and nothing is freed; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CVtable012b9584_CVtable012b9584_00c69870.cpp"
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
CReverbDspEngine::CReverbDspEngine() { m_pvParams = 0; m_pvParamsNew = 0; m_pvParamsIncoming = 0; m_uiSizeOfParams = 0; m_bIsFading = false; }
CReverbDspEngine::~CReverbDspEngine() { }
void CReverbDspEngine::Commit(void*, bool) { }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { return false; }
void CReverbDspEngine::Clear() { }
bool CReverbDspEngine::CreateParameterBuffers() { return false; }
void CReverbDspEngine::DestroyParameterBuffers() { }
extern "C" void* __cdecl CodaMalloc(unsigned int) { return 0; }
extern "C" void __cdecl CodaFree(void*) { }
void CFloatReverbDspEngine::CreateComponents(CFloatReverbConstants*, void*, int*) { }
CFloatAllpassSection::~CFloatAllpassSection() { }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { return false; }
void CFloatReverbDspEngine::Clear() { }
CFloatDiffuser::CFloatDiffuser() { }
CFloatDiffuser::~CFloatDiffuser() { }
void CFloatDiffuser::Release() { }
CFloatLongReverb::CFloatLongReverb() { }
static bool Kept(const CFloatReverbConstants* f)        // the constructor's values and the four lengths
{ return f->m_uiNumOutputs == 2 && f->m_uiSamplesPerSecond == 48000 && f->m_uiMaxModulationSamples == 0 && f->m_ShortRvbConstants[0].uiBufferLength == 21 && f->m_ShortRvbConstants[3].uiBufferLength == 24; }
static CFloatReverbConstants* Make(void* raw) { CFloatReverbConstants* f = new (raw) CFloatReverbConstants; for (int i = 0; i < 4; ++i) f->m_ShortRvbConstants[i].uiBufferLength = 21 + i; return f; }

int main()
{
    static double raw[sizeof(CFloatReverbConstants) / 8 + 2];
    CReverbConstants base; void* baseTable = *(void**)&base;
    CFloatReverbConstants* f = Make(raw);
    bool ok = Kept(f) && sizeof(CFloatReverbConstants) == 0x2c && sizeof(CReverbConstants) == 0x1c && *(void**)raw != baseTable;
    f->CFloatReverbConstants::~CFloatReverbConstants();
    ok = ok && *(void**)raw == baseTable && Kept(f) && g_frees == 0 && g_n == 0;
    std::printf(ok ? "00c69870_TEST PASS\n" : "00c69870_TEST FAIL\n");
    return ok ? 0 : 1;
}
