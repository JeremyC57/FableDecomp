// Behaviour test for 0x00C6A280 CFloatShortReverb::CFloatShortReverb -- the base, then the four modules, each with its filter; every other byte is left alone; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c6/CReverbTapBank_CReverbTapBank_00c6a280.cpp"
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
    static double raw[sizeof(CFloatShortReverb) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw); g_origin = (char*)raw;
    CFloatShortReverb* p = new (raw) CFloatShortReverb;
    static const int want[] = { 0, 4, 8, 44, 48, 84, 88, 124, 128 };
    bool ok = Logged(want, sizeof want / sizeof want[0]) && sizeof(CFloatShortReverb) == 0xb0 && (char*)&p->m_shortReverbModule - (char*)p == 0x4 && (char*)&p->m_uiNumOutputs - (char*)p == 0xa4;
    static const int written[] = { 0x0, 0x4, 0x8, 0x2c, 0x30, 0x54, 0x58, 0x7c, 0x80 };          // the class-table pointers
    for (int i = 0; i < (int)(sizeof raw / 4); ++i) {
        bool expected = false;
        for (int k = 0; k < (int)(sizeof written / sizeof written[0]); ++k) if (written[k] == i * 4) expected = true;
        if ((((unsigned int*)raw)[i] == 0x3c3c3c3c) == expected) ok = false;
    }
    std::printf(ok ? "00c6a280_TEST PASS\n" : "00c6a280_TEST FAIL\n");
    return ok ? 0 : 1;
}
