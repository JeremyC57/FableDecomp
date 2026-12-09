// Behaviour test (row 0x00C6DBA0, linked against the row object over engine/CSalRenderPan.h) of CSalRenderPan::Process: without a pending
// update output k (k = 0, 1, and 2, 3 only when the platform has four or more software output channels) gets input * pan[k].gain >> 15
// (Q15, arithmetic shift; nothing for gain 0) from the CURRENT parameter set; with an update it clears m_bUpdate, fades pan[k] of the
// current set out of output k, swaps the parameter sets and fades pan[k] of the new current set into output k, in that order, and never
// runs the steady mix.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALRENDERPAN_MIXFADE
#define FABLE_RETAIL_CSALRENDERPAN_MIX
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderPan.h"
#include "engine/CSalPlatform.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
extern "C" void* __cdecl CodaMalloc(unsigned int n) { void* p = std::malloc(n); std::memset(p, 0x5a, n); return p; }
extern "C" void __cdecl CodaFree(void* p) { std::free(p); }
CSalRender::CSalRender() : m_fGain(0.0f), m_bUpdate(false) { }
CSalRender::~CSalRender() { }
void CSalRender::ClearFilterHistory() { }
template <class T> static T& At(void* o, unsigned off) { return *reinterpret_cast<T*>(static_cast<char*>(o) + off); }
static FilterPan* Cur(void* o) { return At<FilterPan*>(o, 0x58); }
static FilterPan* New(void* o) { return At<FilterPan*>(o, 0x5C); }
static unsigned char g_platform[0x200];
CSalPlatform* g_pSal = reinterpret_cast<CSalPlatform*>(g_platform);
static void SetChannels(unsigned n) { *reinterpret_cast<unsigned int*>(g_platform + 0x1bc) = n; }
static char g_log[64]; static const FilterPan* g_logF[64]; static int* g_logD[64]; static const short* g_logS[64]; static int g_n = 0;
static void Rec(char k, const short* s, const FilterPan* f, int* d) { if (g_n < 64) { g_log[g_n] = k; g_logS[g_n] = s; g_logF[g_n] = f; g_logD[g_n] = d; } ++g_n; }
void CSalRenderPan::MixFadeIn(const short* s, const FilterPan* f, int* d) { Rec('I', s, f, d); }
void CSalRenderPan::MixFadeOut(const short* s, const FilterPan* f, int* d) { Rec('O', s, f, d); }
CSalRenderPan::CSalRenderPan() { m_pParamsCurrent = &m_paramsA; m_pParamsNew = &m_paramsB; std::memset(&m_paramsA, 0, sizeof(m_paramsA)); std::memset(&m_paramsB, 0, sizeof(m_paramsB)); }
CSalRenderPan::~CSalRenderPan() { }
void CSalRenderPan::SetGain(float, const float*, bool) { }
void CSalRenderPan::SetPosition(float, float, float, float, const float*, bool, bool) { }
static const unsigned short GAIN[4] = { 0x6000, 0x1234, 0x7fff, 0x0801 };
int main()
{
    bool ok = true;
    CSalRender* r = new CSalRenderPan;
    short src[128]; for (int i = 0; i < 128; ++i) src[i] = (short)((i & 1) ? -(1000 + i * 237) : (1000 + i * 237));
    int base[4] = { 7, -3, 11, 5 };
    int o[4][128];
    for (int k = 0; k < 4; ++k) for (int i = 0; i < 128; ++i) o[k][i] = base[k];
    int* out[4] = { o[0], o[1], o[2], o[3] };
    FilterPan* cur = Cur(r); FilterPan* nw = New(r);
    for (int k = 0; k < 4; ++k) { cur[k].gain = GAIN[k]; cur[k].gainDelta = 0x40; nw[k].gain = 0x2222; }
    SetChannels(2);                                     // two channels: outputs 0 / 1 only, each with its own pan gain
    r->Process(src, out);
    for (int i = 0; i < 128; ++i)
        ok = ok && o[0][i] == base[0] + ((src[i] * GAIN[0]) >> 15) && o[1][i] == base[1] + ((src[i] * GAIN[1]) >> 15)
                && o[2][i] == base[2] && o[3][i] == base[3];
    ok = ok && g_n == 0 && Cur(r) == cur;
    SetChannels(4);
    r->Process(src, out);
    for (int i = 0; i < 128; ++i)
        ok = ok && o[0][i] == base[0] + 2 * ((src[i] * GAIN[0]) >> 15) && o[2][i] == base[2] + ((src[i] * GAIN[2]) >> 15)
                && o[3][i] == base[3] + ((src[i] * GAIN[3]) >> 15);
    cur[1].gain = 0; cur[3].gain = 0;                   // gain 0: that output is left alone, the others still mix
    r->Process(src, out);
    for (int i = 0; i < 128; ++i)
        ok = ok && o[1][i] == base[1] + 2 * ((src[i] * GAIN[1]) >> 15) && o[3][i] == base[3] + ((src[i] * GAIN[3]) >> 15)
                && o[0][i] == base[0] + 3 * ((src[i] * GAIN[0]) >> 15) && o[2][i] == base[2] + 2 * ((src[i] * GAIN[2]) >> 15);
    ok = ok && g_n == 0;
    At<bool>(r, 0x24) = true;                           // pending update, four channels
    r->Process(src, out);
    ok = ok && !At<bool>(r, 0x24) && Cur(r) == nw && New(r) == cur && g_n == 8;
    for (int k = 0; k < 8 && ok; ++k)
        ok = g_log[k] == (k < 4 ? 'O' : 'I') && g_logS[k] == src && g_logF[k] == (k < 4 ? cur : nw) + (k & 3) && g_logD[k] == out[k & 3];
    ok = ok && o[0][0] == base[0] + 3 * ((src[0] * GAIN[0]) >> 15);
    g_n = 0; SetChannels(2); At<bool>(r, 0x24) = true;  // pending update, two channels: outputs 2 / 3 are skipped both times
    r->Process(src, out);
    ok = ok && !At<bool>(r, 0x24) && Cur(r) == cur && New(r) == nw && g_n == 4;
    for (int k = 0; k < 4 && ok; ++k)
        ok = g_log[k] == (k < 2 ? 'O' : 'I') && g_logF[k] == (k < 2 ? nw : cur) + (k & 1) && g_logD[k] == out[k & 1];
    g_n = 0; SetChannels(4);                            // after the swap the steady mix reads the new current set
    for (int k = 0; k < 4; ++k) { cur[k].gain = 0; nw[k].gain = 0; }
    Cur(r)[2].gain = 0x4000;
    int before = o[2][5];
    r->Process(src, out);
    ok = ok && o[2][5] == before + ((src[5] * 0x4000) >> 15) && g_n == 0;
    delete r;
    if (!ok) { std::printf("00c6dba0_TEST FAIL\n"); return 1; }
    std::printf("00c6dba0_TEST PASS\n");
    return 0;
}