// Behaviour test for CReverbDspProcessor::~CReverbDspProcessor: the last object frees the shared kernels and clears the pointer, earlier ones only drop the count (retail 0x00C74450). The row's own source is compiled in.
#include "../src/compiled/00/c7/CVtable012bf050_CVtable012bf050_00c74450.cpp"
#include <stdio.h>
#include <stdlib.h>
#pragma optimize("", on)
struct Probe : CReverbDspProcessor { static CReverbFns*& Dsp() { return m_pDSP; } static int& Count() { return m_iDSP_ResourceCount; } };   // opens the protected statics
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
static int g_frees = 0;
static void* g_lastFreed = 0;
void __cdecl CReverbFns::operator delete(void* p) { ++g_frees; g_lastFreed = p; }
CReverbDspProcessor::CReverbDspProcessor() { ++m_iDSP_ResourceCount; }
static int fail() { printf("00c74450_TEST FAIL\n"); return 1; }
int main()
{
    static int table;
    Probe::Dsp() = reinterpret_cast<CReverbFns*>(&table);
    {
        CReverbDspProcessor a;
        {
            CReverbDspProcessor b;
            if (Probe::Count() != 2) return fail();
        }
        if (g_frees != 0 || Probe::Count() != 1 || Probe::Dsp() != reinterpret_cast<CReverbFns*>(&table)) return fail();
    }
    if (g_frees != 1 || g_lastFreed != &table || Probe::Count() != 0 || Probe::Dsp() != 0) return fail();
    printf("00c74450_TEST PASS\n");
    return 0;
}
