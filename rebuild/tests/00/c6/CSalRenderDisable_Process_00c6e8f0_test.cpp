// Behaviour test (row 0x00C6E8F0, linked against the row object over engine/CSalRenderDisable.h) of CSalRenderDisable::Process: without a
// pending update each output gets input * gain >> 15 (Q15, arithmetic shift; nothing for gain 0), outputs 2 / 3 only when the platform has
// four or more software output channels; with an update it clears m_bUpdate, fades the current set out of outputs 0, 1 (2, 3), swaps the
// parameter sets and fades the new current set in, in that order, and never runs the steady mix.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#define FABLE_RETAIL_CSALRENDERDISABLE_MIXFADE
#define FABLE_RETAIL_CSALRENDERDISABLE_MIX
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderDisable.h"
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
static FilterPan* Cur(void* o) { return At<FilterPan*>(o, 0x30); }
static FilterPan* New(void* o) { return At<FilterPan*>(o, 0x34); }
static unsigned char g_platform[0x200];
CSalPlatform* g_pSal = reinterpret_cast<CSalPlatform*>(g_platform);
static void SetChannels(unsigned n) { *reinterpret_cast<unsigned int*>(g_platform + 0x1bc) = n; }
static char g_log[64][3]; static const FilterPan* g_logF[64]; static int* g_logD[64]; static int g_n = 0;
static void Rec(char k, const short* s, const FilterPan* f, int* d) { if (g_n < 64) { g_log[g_n][0] = k; g_log[g_n][1] = s ? 1 : 0; g_logF[g_n] = f; g_logD[g_n] = d; ++g_n; } }
void CSalRenderDisable::MixFadeIn(const short* s, const FilterPan* f, int* d) { Rec('I', s, f, d); }
void CSalRenderDisable::MixFadeOut(const short* s, const FilterPan* f, int* d) { Rec('O', s, f, d); }
CSalRenderDisable::CSalRenderDisable() { m_pParamsCurrent = &m_paramsA; m_pParamsNew = &m_paramsB; std::memset(&m_paramsA, 0, 8); }
CSalRenderDisable::~CSalRenderDisable() { }
void CSalRenderDisable::SetGain(float, const float*, bool) { }
void CSalRenderDisable::SetPosition(float, float, float, float, const float*, bool, bool) { }
int main()
{
    bool ok = true;
    CSalRender* r = new CSalRenderDisable;
    short src[128]; for (int i = 0; i < 128; ++i) src[i] = (short)((i & 1) ? -(1000 + i * 37) : (1000 + i * 37));
    int o0[128], o1[128], o2[128], o3[128];
    for (int i = 0; i < 128; ++i) { o0[i] = 7; o1[i] = -3; o2[i] = 11; o3[i] = 5; }
    int* out[4] = { o0, o1, o2, o3 };
    FilterPan* cur = Cur(r); FilterPan* nw = New(r);
    cur->gain = 0x6000; cur->gainDelta = 0x40;
    SetChannels(2);
    r->Process(src, out);
    for (int i = 0; i < 128; ++i) {
        int v = (src[i] * 0x6000) >> 15;
        ok = ok && o0[i] == 7 + v && o1[i] == -3 + v && o2[i] == 11 && o3[i] == 5;
    }
    ok = ok && g_n == 0 && Cur(r) == cur;
    SetChannels(4);
    r->Process(src, out);
    for (int i = 0; i < 128; ++i) {
        int v = (src[i] * 0x6000) >> 15;
        ok = ok && o0[i] == 7 + 2 * v && o2[i] == 11 + v && o3[i] == 5 + v;
    }
    cur->gain = 0;                                      // gain 0: the steady mix leaves every output alone
    r->Process(src, out);
    ok = ok && o0[0] == 7 + 2 * ((src[0] * 0x6000) >> 15) && o3[1] == 5 + ((src[1] * 0x6000) >> 15) && g_n == 0;
    At<bool>(r, 0x24) = true;                           // pending update, four channels
    r->Process(src, out);
    ok = ok && !At<bool>(r, 0x24) && Cur(r) == nw && New(r) == cur && g_n == 8;
    for (int k = 0; k < 8 && ok; ++k)
        ok = g_log[k][0] == (k < 4 ? 'O' : 'I') && g_log[k][1] == 1 && g_logF[k] == (k < 4 ? cur : nw) && g_logD[k] == out[k & 3];
    ok = ok && o0[0] == 7 + 2 * ((src[0] * 0x6000) >> 15);
    g_n = 0; SetChannels(2); At<bool>(r, 0x24) = true;  // pending update, two channels: outputs 2 / 3 are skipped both times
    r->Process(src, out);
    ok = ok && !At<bool>(r, 0x24) && Cur(r) == cur && New(r) == nw && g_n == 4;
    for (int k = 0; k < 4 && ok; ++k)
        ok = g_log[k][0] == (k < 2 ? 'O' : 'I') && g_logF[k] == (k < 2 ? nw : cur) && g_logD[k] == out[k & 1];
    delete r;
    if (!ok) { std::printf("00c6e8f0_TEST FAIL\n"); return 1; }
    std::printf("00c6e8f0_TEST PASS\n");
    return 0;
}