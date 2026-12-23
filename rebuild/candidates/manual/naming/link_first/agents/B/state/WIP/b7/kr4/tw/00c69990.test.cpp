// Behaviour test for 0x00C69990 CFloatLongReverbModule::~CFloatLongReverbModule -- the base, then the filter at +0x10, in reverse order; the storage stays; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CReverbDiffuserStage_CReverbDiffuserStage_00c69990.cpp"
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

int main()
{
    static double raw[4 * sizeof(CFloatLongReverbModule) / 8 + 2]; g_origin = (char*)raw;
    CFloatLongReverbModule* p = new (raw) CFloatLongReverbModule; g_n = 0;
    p->CFloatLongReverbModule::~CFloatLongReverbModule();                                  // the destructor itself, not through the class table
    static const int want[] = { -17, -1 };
    bool ok = Logged(want, sizeof want / sizeof want[0]) && g_frees == 0 && sizeof(CFloatLongReverbModule) == 0x28;
    int bases = 0;
    { CFloatLongReverbModule parts[4]; g_n = 0; }
    for (int i = 0; i < g_n; ++i) ++bases;
    ok = ok && bases == 4 * 2 && g_frees == 0;
    std::printf(ok ? "00c69990_TEST PASS\n" : "00c69990_TEST FAIL\n");
    return ok ? 0 : 1;
}
