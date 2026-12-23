// Behaviour test for 0x00C75980 CFloatLongReverb::CFloatLongReverb -- the base, then the three filters, then the two modules, each with its filter, no constants yet; every other byte is left alone; the row's own source is compiled in
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CReverbDiffuser_CReverbDiffuser_00c75980.cpp"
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

int main()
{
    static double raw[sizeof(CFloatLongReverb) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw); g_origin = (char*)raw;
    CFloatLongReverb* p = new (raw) CFloatLongReverb;
    static const int want[] = { 0, 4, 24, 44, 64, 80, 104, 120 };
    bool ok = Logged(want, sizeof want / sizeof want[0]) && sizeof(CFloatLongReverb) == 0x9c && (char*)&p->m_longReverbModule - (char*)p == 0x40 && (char*)&p->m_pRvbConstants - (char*)p == 0x90 && p->m_pRvbConstants == 0;
    static const int written[] = { 0x0, 0x4, 0x18, 0x2c, 0x40, 0x50, 0x68, 0x78, 0x90 };          // the class-table pointers and the constants
    for (int i = 0; i < (int)(sizeof raw / 4); ++i) {
        bool expected = false;
        for (int k = 0; k < (int)(sizeof written / sizeof written[0]); ++k) if (written[k] == i * 4) expected = true;
        if ((((unsigned int*)raw)[i] == 0x3c3c3c3c) == expected) ok = false;
    }
    std::printf(ok ? "00c75980_TEST PASS\n" : "00c75980_TEST FAIL\n");
    return ok ? 0 : 1;
}
