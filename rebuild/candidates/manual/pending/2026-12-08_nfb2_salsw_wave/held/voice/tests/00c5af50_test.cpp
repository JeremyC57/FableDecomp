// Pass: 00c5af50_TEST PASS
// Behaviour test for 0x00C5AF50 CSalSwBaseVoice::ProcessSilence (production-linked: the row object supplies ProcessSilence; a
//   test-only link leaves it unresolved). The test defines the two statics, the buffer's dtor chain, a counting Add stub, and the
//   public SetPlayCursor as the harness entry (called non-virtually on raw storage: no vtable, no constructor).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"
#include <stdio.h>
#include <string.h>
extern "C" void __cdecl CodaFree(void*) {}
CCodaObjectBase::~CCodaObjectBase() {}
CSalSwBuffer::~CSalSwBuffer() {}
CSalSwBuffer CSalSwBaseVoice::m_ProcessBuffer;
CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer;
static unsigned int g_add, g_addCalls;
void CSalSwBuffer::Add(unsigned int n) { g_add = n; ++g_addCalls; }
static unsigned int g_n, g_ch, g_wr;
static short g_data[6 * 16];
static unsigned int g_srcAfter;
void CSalSwBaseVoice::SetPlayCursor(unsigned int nSamples)
{
    unsigned int* r = reinterpret_cast<unsigned int*>(&m_ProcessBuffer);   // header layout: data +4, objects +8, size +0xC, write +0x18
    r[1] = (unsigned int)(size_t)g_data; r[2] = 16; r[3] = 2; r[4] = 6; r[5] = 0; r[6] = g_wr; r[7] = 0;
    m_BufferDesc.nChannels = g_ch;
    m_uiSrcCount = 0x777;
    ProcessSilence(nSamples);
    g_srcAfter = m_uiSrcCount;
}
int main()
{
    static double storage[(sizeof(CSalSwBaseVoice) + 7) / 8];
    CSalSwBaseVoice* v = reinterpret_cast<CSalSwBaseVoice*>(storage);
    int ok = 1;
    for (g_ch = 0; g_ch <= 6; ++g_ch) for (g_wr = 0; g_wr < 16; ++g_wr) for (g_n = 0; g_wr + g_n <= 16; ++g_n) {
        memset(g_data, 0x5A, sizeof g_data); g_addCalls = 0; g_add = 0xFFFF;
        v->CSalSwBaseVoice::SetPlayCursor(g_n);
        for (unsigned int c = 0; c < 6; ++c) for (unsigned int i = 0; i < 16; ++i) {
            short want = (c < g_ch && i >= g_wr && i < g_wr + g_n) ? 0 : (short)0x5A5A;
            if (g_data[c * 16 + i] != want) ok = 0;
        }
        if (g_addCalls != 1 || g_add != g_n || g_srcAfter != 0) ok = 0;
    }
    if (!ok) { printf("00c5af50_TEST FAIL\n"); return 1; }
    printf("00c5af50_TEST PASS\n");
    return 0;
}
