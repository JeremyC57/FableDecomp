// Behaviour test of 0x00C546E0: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#define FABLE_RETAIL_CSALMIXER_DISCRETE_FRAMES
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "engine/CSalSwReverb.h"
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
static unsigned char* Raw(void* p, int offset) { return (unsigned char*)p + offset; }
static int g_converted = 0, g_mixed = 0; static bool g_result = true; static bool g_valid = false; static void* g_input = 0; static void* g_self = 0; static float* g_first = 0;
extern "C" void __cdecl salFrameIntToFloatInplace(float* block) { CHECK(block == g_input); ++g_converted; }
bool CFloatReverbEngine::Process(void* pvInput, bool bInputValid, void** ppvOutput, unsigned int n)
{
    CHECK(this == g_self && pvInput == g_input && bInputValid == g_valid && n == 128);
    float** out = (float**)ppvOutput; g_first = out[0];
    CHECK(((unsigned long)out[0] & 15) == 0);
    for (int c = 0; c < 4; ++c) { CHECK(out[c] == out[0] + 128 * c); for (int i = 0; i < 128; ++i) CHECK(out[c][i] == 0.0f); }
    out[0][0] = 0.5f; out[3][127] = 0.25f;
    return g_result;
}
void CSalMixer::MixFrameDiscreteQuad(const float* p) { CHECK(this == (void*)&g_mixed && p == g_first && p[0] == 0.5f && p[511] == 0.25f); ++g_mixed; }
int main()
{
    static double block[0x900 / 8]; static float input[128];
    g_input = input; g_self = Raw(block, 0x2f8);
    *(void**)Raw(block, 0x21c) = input; *(void**)Raw(block, 0x220) = &g_mixed;
    CSalSwReverb* r = (CSalSwReverb*)block;
    r->CSalSwReverb::Process();
    CHECK(g_converted == 0 && g_mixed == 1);                                    // no valid input: no conversion, the tail is still mixed
    *Raw(block, 8) = 1; g_valid = true;
    r->CSalSwReverb::Process();
    CHECK(g_converted == 1 && g_mixed == 2);
    g_result = false;
    r->CSalSwReverb::Process();
    CHECK(g_converted == 2 && g_mixed == 2);
    if (g_fail) return 1;
    printf("00c546e0_TEST PASS\n");
    return 0;
}
