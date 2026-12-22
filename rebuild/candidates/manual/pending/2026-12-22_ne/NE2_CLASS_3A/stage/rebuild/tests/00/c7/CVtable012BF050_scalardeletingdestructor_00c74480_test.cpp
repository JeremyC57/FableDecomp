// Behaviour test for the scalar deleting destructor of CReverbDspProcessor: `delete` releases the shared kernels and then frees the object (retail 0x00C74480). The row's own source is compiled in.
#include "../src/compiled/00/c7/CVtable012BF050_scalardeletingdestructor_00c74480.cpp"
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
static int fail() { printf("00c74480_TEST FAIL\n"); return 1; }
int main()
{
    static int table;
    Probe::Dsp() = reinterpret_cast<CReverbFns*>(&table);
    CReverbDspProcessor* a = new CReverbDspProcessor;
    CReverbDspProcessor* b = new CReverbDspProcessor;
    delete a;
    if (g_frees != 0 || Probe::Count() != 1) return fail();
    delete b;
    if (g_frees != 1 || g_lastFreed != &table || Probe::Dsp() != 0 || Probe::Count() != 0) return fail();
    printf("00c74480_TEST PASS\n");
    return 0;
}
