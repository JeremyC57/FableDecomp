// Behaviour test for CReverbDspProcessor::CReverbDspProcessor: the first object creates the kernels, later ones only count (retail 0x00C74420). The row's own source is compiled in.
#include "../src/compiled/00/c7/CVtable012bf050_CVtable012bf050_00c74420.cpp"
#include <stdio.h>
#include <stdlib.h>
#pragma optimize("", on)
struct Probe : CReverbDspProcessor { static CReverbFns*& Dsp() { return m_pDSP; } static int& Count() { return m_iDSP_ResourceCount; } };   // opens the protected statics
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
static int fail() { printf("00c74420_TEST FAIL\n"); return 1; }
static int g_created = 0;
static int g_fakeOps;
bool CReverbDspProcessor::CreateProcessor()
{
    ++g_created;
    m_pDSP = reinterpret_cast<CReverbFns*>(&g_fakeOps);
    m_iDSP_ResourceCount = 1;
    return true;
}
CReverbDspProcessor::~CReverbDspProcessor() { }
int main()
{
    CReverbDspProcessor a;
    if (g_created != 1 || Probe::Count() != 1 || Probe::Dsp() == 0) return fail();
    CReverbDspProcessor b;
    CReverbDspProcessor c;
    if (g_created != 1 || Probe::Count() != 3) return fail();
    printf("00c74420_TEST PASS\n");
    return 0;
}
