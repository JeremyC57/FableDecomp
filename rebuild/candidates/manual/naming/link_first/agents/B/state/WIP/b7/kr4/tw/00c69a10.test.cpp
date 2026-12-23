// Behaviour test for 0x00C69A10 CFloatShortReverbModule scalar deleting destructor -- the destructor, then ::operator delete when bit 0 of the flags is set; it returns the object; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CLandscapeBackgroundPatch_vectordeletingdestructor_00c69a10.cpp"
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

typedef void* (__fastcall* FDelete)(void* self, int, unsigned int flags);    // the first slot of the class table, called as the member it is
int main()
{
    static double raw[sizeof(CFloatShortReverbModule) / 8 + 2]; g_origin = (char*)raw;
    CReverbDspProcessor* p = new (raw) CFloatShortReverbModule; g_n = 0;
    static const int want[] = { -5, -1 };
    bool ok = (**(FDelete**)p)(p, 0, 0) == raw && Logged(want, sizeof want / sizeof want[0]) && g_frees == 0;
    p = new (raw) CFloatShortReverbModule; g_n = 0;
    ok = ok && (**(FDelete**)p)(p, 0, 1) == raw && Logged(want, sizeof want / sizeof want[0]) && g_frees == 1 && g_freed == raw;
    p = new (raw) CFloatShortReverbModule; g_n = 0;
    delete p;                                            // the compiler's own call
    ok = ok && Logged(want, sizeof want / sizeof want[0]) && g_frees == 2 && g_freed == raw;
    std::printf(ok ? "PASS_00c69a10\n" : "00c69a10_TEST FAIL\n");
    return ok ? 0 : 1;
}
