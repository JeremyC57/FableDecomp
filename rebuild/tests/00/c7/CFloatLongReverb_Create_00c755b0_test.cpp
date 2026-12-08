// 00c755b0 test: CFloatLongReverb::Create -- filters cleared only with memory, tokens min / per module / max, one second of samples.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_REVERBMATH_ORIGINAL_DS_FTOI_PASS26
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CFLOATLONGREVERB_CREATE
#define FABLE_RETAIL_CFLOATLONGREVERBMODULE_CREATE
#include "engine/CFloatLongReverb.h"
#include "engine/CReverbConstants.h"
#include "engine/ReverbMath.h"

void CFloatLongReverb::Create(CReverbConstants* pRvbConstants, void*& pvStaticData, int* piSizeOfStaticData, int& iFaderToken)
{
    unsigned int i;
    if (pvStaticData) {
        m_pRvbConstants = pRvbConstants;
        for (i = 0; i < 3; i++)
            m_filter[i].Clear();
    }
    m_iMyFaderTokenMin = iFaderToken;
    iFaderToken++;
    unsigned int uiNumSamples = ds_ftoi((float)pRvbConstants->m_uiSamplesPerSecond);
    for (i = 0; i < 2; i++) {
        m_longReverbModule[i].Create(uiNumSamples, pvStaticData, piSizeOfStaticData, iFaderToken);
        iFaderToken++;
    }
    m_iMyFaderTokenMax = iFaderToken;
}

static void* g_this[8]; static int g_n;
static unsigned int g_len[4]; static int g_tok[4]; static void* g_mem[4]; static int* g_size[4]; static int g_m;
void CFloatFilter::Clear() { if (g_n < 8) g_this[g_n] = this; g_n++; }
void CFloatLongReverbModule::Create(unsigned int n, void*& p, int* ps, int tok)
{ if (g_m < 4) { g_len[g_m] = n; g_tok[g_m] = tok; g_mem[g_m] = &p; g_size[g_m] = ps; } g_m++; }
static int rd(const unsigned char* b, int off) { int v; memcpy(&v, b + off, 4); return v; }
int main()
{
    int ok = 1;
    for (int pass = 0; pass != 2; ++pass) {
        union { double a; unsigned char b[sizeof(CFloatLongReverb)]; } rv;
        union { double a; unsigned char b[sizeof(CReverbConstants)]; } kc;
        memset(rv.b, 0xAB, sizeof(rv.b)); memset(kc.b, 0, sizeof(kc.b));
        CReverbConstants* k = reinterpret_cast<CReverbConstants*>(kc.b);
        k->m_uiSamplesPerSecond = 44100u;
        CFloatLongReverb* r = reinterpret_cast<CFloatLongReverb*>(rv.b);
        float mem[4]; void* p = pass ? (void*)mem : (void*)0; int size = 0; int token = 7;
        g_n = g_m = 0;
        r->Create(k, p, &size, token);
        ok = ok && token == 10 && rd(rv.b, 0x94) == 7 && rd(rv.b, 0x98) == 10 && g_m == 2;
        ok = ok && g_tok[0] == 8 && g_tok[1] == 9 && g_len[0] == 44100u && g_len[1] == 44100u;
        ok = ok && g_mem[0] == (void*)&p && g_size[1] == &size;
        ok = ok && (unsigned char*)g_mem[0] != 0;
        if (pass) {
            ok = ok && g_n == 3 && g_this[0] == (void*)(rv.b + 4) && g_this[2] == (void*)(rv.b + 0x2c);
            ok = ok && rd(rv.b, 0x90) == (int)(size_t)k;
        } else {
            ok = ok && g_n == 0 && rd(rv.b, 0x90) == (int)0xABABABAB;
        }
    }
    if (!ok) { printf("00c755b0_TEST FAIL\n"); return 1; }
    printf("00c755b0_TEST PASS\n");
    return 0;
}