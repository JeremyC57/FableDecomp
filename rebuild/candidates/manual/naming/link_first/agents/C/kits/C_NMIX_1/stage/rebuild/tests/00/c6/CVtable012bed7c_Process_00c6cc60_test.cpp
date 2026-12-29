// Behaviour test (NF447, linked against the row object over engine/CSalRenderPanDelay*.h) of
// CSalRenderPanDelay::Process 0x00C6CC60: each output channel gets the input delayed by its itd at its Q15 gain (channels 2 / 3 only
// on a 4-speaker platform); an update fades the current set out, swaps the sets and clears m_bUpdate; the last 32 samples become the history.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_CSALMUTEX_ENTER_LEAVE
#include "engine/CSalRenderPanDelaySSE2.h"
#include "engine/CSalRenderPanDelayMMX.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
static int g_frees = 0, g_baseCtors = 0, g_baseDtors = 0;
extern "C" void* __cdecl CodaMalloc(unsigned int n) { void* p = std::malloc(n); std::memset(p, 0x5a, n); return p; }
extern "C" void __cdecl CodaFree(void* p) { ++g_frees; std::free(p); }
CSalRender::CSalRender() : m_fGain(0.0f), m_bUpdate(false) { ++g_baseCtors; }
CSalRender::~CSalRender() { ++g_baseDtors; }
void CSalRender::ClearFilterHistory() { }
// Retail layout (engine/CSalRenderPanDelay.h): the test reads protected / private members at their retail offsets.
template <class T> static T& At(void* o, unsigned off) { return *reinterpret_cast<T*>(static_cast<char*>(o) + off); }
static short*& Audio(void* o) { return At<short*>(o, 0x178); }
static FilterPanDelay* Params(void* o, unsigned which) { return At<FilterPanDelay*>(o, which ? 0x1e0 : 0x1dc); }
static int g_called = 0;
static int g_updates = 0; static bool g_lastNew = false;
class CSalPlatform;
static unsigned long g_platform[0x1d8 / 4];                                 // the platform object g_pSal points at
static unsigned long& g_outputChannels = g_platform[0x1bc / 4];             // CSalPlatform::GetSWOutputChannels reads it
CSalPlatform* g_pSal = reinterpret_cast<CSalPlatform*>(g_platform);
CSalRenderPanDelay::CSalRenderPanDelay() { m_pAudio = reinterpret_cast<short*>((reinterpret_cast<unsigned long>(m_audioBuffer + 32) + 15) & ~15UL); std::memset(&m_paramsA, 0, sizeof(m_paramsA)); std::memset(&m_paramsB, 0, sizeof(m_paramsB)); m_pParamsCurrent = &m_paramsA; m_pParamsNew = &m_paramsB; for (int i = 0; i < 6; ++i) { m_fGainPan[i] = 0.0f; m_itd[i] = 0; } }
CSalRenderPanDelay::~CSalRenderPanDelay() { }
void CSalRenderPanDelay::ClearFilterHistory() { g_called = 0xcad0; }
void CSalRenderPanDelay::SetGain(float, const float*, bool) { g_called = 0xd120; }
void CSalRenderPanDelay::SetPosition(float, float, float, float, const float*, bool, bool) { g_called = 0xd150; }
void CSalRenderPanDelaySSE2::ClearFilterHistory() { g_called = 0xd560; }
void CSalRenderPanDelaySSE2::Process(const short*, int*(&)[4]) { g_called = 0xd630; }
void CSalRenderPanDelayMMX::ClearFilterHistory() { g_called = 0xf300; }
void CSalRenderPanDelayMMX::Process(const short*, int*(&)[4]) { g_called = 0xf3e0; }
void CSalRenderPanDelay::Params3DInit(FilterPanDelay*, float, unsigned) { g_called = 0xcef0; }
void CSalRenderPanDelay::UpdateFilters(const bool bNew) { ++g_updates; g_lastNew = bNew; }
static unsigned long g_seed = 1;
static int Random(int n) { g_seed = g_seed * 214013 + 2531011; return (int)((g_seed >> 16) % (unsigned long)n); }
// Random samples, delays, gains and steps in both sets, two and four channels, steady and updating, against the sums written out here.
static bool Every(CSalRender* r)
{
    __declspec(align(16)) static int o[5][128]; __declspec(align(16)) static short src[128]; static short line[160]; static int want[5][128]; int* out[4] = { o[0], o[1], o[2], o[3] };
    for (int k = 0; k < 64; ++k) {
        int channels = k & 1 ? 4 : 2, i, c; bool update = (k & 2) != 0; const short* s = line + 32;
        for (i = 0; i < 160; ++i) line[i] = (short)(Random(0x8000) * 2 - 0x8000 + (i & 1)); for (i = 0; i < 128; ++i) src[i] = s[i];
        short* a = Audio(r); for (i = 0; i < 32; ++i) a[i - 32] = line[i]; a[128] = 0x5A5A;
        for (c = 0; c < 8; ++c) { FilterPanDelay& f = Params(r, c >> 2)[c & 3]; f.itd = Random(33); f.gain = (unsigned short)(Random(4) ? 1 + Random(0x3000) : 0); f.gainDelta = (short)(Random(4) ? Random(0x81) - 0x40 : 0); }
        for (c = 0; c < 5; ++c) for (i = 0; i < 128; ++i) o[c][i] = want[c][i] = Random(0x8000);
        FilterPanDelay* cur = Params(r, 0); FilterPanDelay* nw = Params(r, 1); At<bool>(r, 0x24) = update; g_outputChannels = channels;
        r->Process(src, out);
        if (At<bool>(r, 0x24) || Params(r, 0) != (update ? nw : cur) || Params(r, 1) != (update ? cur : nw)) return false;
        for (c = 0; c < channels; ++c) {
            const FilterPanDelay& f = cur[c]; const FilterPanDelay& n = nw[c];
            if (update) { for (i = 0; i < 128; ++i) { if (f.gain) want[c][i] += (s[i - (int)f.itd] * (f.gain - f.gainDelta * i)) >> 15; if (n.gainDelta) want[c][i] += (s[i - (int)n.itd] * (n.gainDelta * i)) >> 15; } }
            else for (i = 0; i < 128; ++i) want[c][i] += (s[i - (int)f.itd] * (f.gain)) >> 15;
        }
        if (std::memcmp(o, want, sizeof o)) return false;
        for (i = 0; i < 128; ++i) if (a[i] != src[i]) return false;
        for (i = 0; i < 32; ++i) if (a[i - 32] != src[96 + i]) return false;
        if (a[128] != 0x5A5A) return false;
    }
    return true;
}
int main()
{
    bool ok = true;
    CSalRender* r = new CSalRenderPanDelay;
    short* a = Audio(r);
    short src[128]; for (int i = 0; i < 128; ++i) src[i] = (short)(1000 + i);
    for (int i = -32; i < 0; ++i) a[i] = 2000;
    int o0[128], o1[128], o2[128], o3[128];
    std::memset(o0, 0, sizeof(o0)); std::memset(o1, 0, sizeof(o1)); std::memset(o2, 0, sizeof(o2)); std::memset(o3, 0, sizeof(o3));
    int* out[4] = { o0, o1, o2, o3 };
    FilterPanDelay* cur = Params(r, 0);
    cur[0].itd = 0; cur[0].gain = 0x4000; cur[1].itd = 2; cur[1].gain = 0x2000; cur[2].itd = 0; cur[2].gain = 0x4000; cur[3].gain = 0;
    g_outputChannels = 2;
    r->Process(src, out);
    ok = ok && o0[5] == (1005 * 0x4000) >> 15 && o1[0] == (2000 * 0x2000) >> 15 && o1[5] == (1003 * 0x2000) >> 15 && o2[5] == 0;
    for (int i = 0; i < 32; ++i) ok = ok && a[i - 32] == src[96 + i];
    g_outputChannels = 4;
    r->Process(src, out);
    ok = ok && o2[5] == (1005 * 0x4000) >> 15 && o3[5] == 0;
    FilterPanDelay* nw = Params(r, 1); nw[0].itd = 0; nw[0].gain = 0; nw[0].gainDelta = 0x100;
    std::memset(o0, 0, sizeof(o0));
    At<bool>(r, 0x24) = true;
    r->Process(src, out);
    ok = ok && !At<bool>(r, 0x24) && Params(r, 0) == nw && Params(r, 1) == cur && o0[0] == (1000 * 0x4000) >> 15;
    ok = ok && Every(r);
    delete r;
    if (!ok) { std::printf("00c6cc60_TEST FAIL\n"); return 1; }
    std::printf("00c6cc60_TEST PASS\n");
    return 0;
}
