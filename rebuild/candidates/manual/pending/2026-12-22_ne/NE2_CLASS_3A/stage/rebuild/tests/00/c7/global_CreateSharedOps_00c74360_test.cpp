// Behaviour test for CReverbDspProcessor::CreateProcessor: picks the SSE or x87 kernels by the CPU flag, count 1 on success (retail 0x00C74360). The row's own source is compiled in.
#include "../src/compiled/00/c7/global_CreateSharedOps_00c74360.cpp"
#include <stdio.h>
#include <stdlib.h>
#pragma optimize("", on)
struct Probe : CReverbDspProcessor { static CReverbFns*& Dsp() { return m_pDSP; } static int& Count() { return m_iDSP_ResourceCount; } };   // opens the protected statics
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
bool g_bUseSimd = false;
static int g_allocs = 0;
static bool g_fail = false;
static int g_simd = 0;
void* __cdecl CDspOps::operator new(unsigned int size) { ++g_allocs; return g_fail ? 0 : malloc(size); }
void __cdecl CDspOps::operator delete(void* p) { free(p); }
CVtable_012bf1f4::CVtable_012bf1f4() { ++g_simd; }
static void Trap() { printf("00c74360_TEST FAIL\n"); exit(3); }
long CDspOps::GetKind() { Trap(); return 0; }
void CDspOps::ScaleRampCopy(float*, const float*, float, float, unsigned int) { Trap(); }
void CDspOps::ScaleRamp(float*, float, float, unsigned int) { Trap(); }
void CDspOps::ScaleCopy(float*, const float*, float, unsigned int) { Trap(); }
void CDspOps::Scale(float*, float, unsigned int) { Trap(); }
void CDspOps::Add(float*, const float*, unsigned int) { Trap(); }
void CDspOps::MixRamp(float*, const float*, float, float, unsigned int) { Trap(); }
void CDspOps::Mix(float*, const float*, float, unsigned int) { Trap(); }
void CDspOps::v08() { Trap(); }
static bool g_ok;
CReverbDspProcessor::CReverbDspProcessor() { g_ok = CreateProcessor(); }   // CreateProcessor is private: called through a member, as in retail
CReverbDspProcessor::~CReverbDspProcessor() { }
static bool Create() { CReverbDspProcessor p; return g_ok; }
int main()
{
    bool ok = Create() && Probe::Dsp() != 0 && g_simd == 0 && Probe::Count() == 1;
    free(Probe::Dsp()); Probe::Count() = 7;
    g_bUseSimd = true; ok = ok && Create() && Probe::Dsp() != 0 && g_simd == 1 && Probe::Count() == 1;
    free(Probe::Dsp()); Probe::Count() = 7;
    g_fail = true; ok = ok && !Create() && Probe::Dsp() == 0 && Probe::Count() == 7 && g_simd == 1 && g_allocs == 3;
    printf(ok ? "00c74360_TEST PASS\n" : "00c74360_TEST FAIL\n");
    return ok ? 0 : 1;
}
