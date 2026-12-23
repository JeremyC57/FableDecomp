// Behaviour test for 0x00C75E90 CFloatShortReverb::Process with a fade -- the module that owns the fading token gets the two-set call, the others the plain one; then four
// crossfeed calls over the same blocks with the matrix rows. The row's own source is compiled in.
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatShortReverb_Process_00c75e90.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c75e90_TEST FAIL\n"); return 1; }
static bool nearly(float a, float b) { float d = a - b; if (d < 0) d = -d; return d < 1e-3f; }
extern "C" const float sc_fDefaultShortReverbCrossfeedGainMatrix[4][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 }, { 9, 10, 11, 12 }, { 13, 14, 15, 16 } };
static int g_kind[4]; static const float* g_out[4]; static float* g_block[4]; static int g_calls = 0; static const CFloatShortReverbModule* g_self[4];
static const CFloatShortReverbModuleParams* g_cur[4]; static const CFloatShortReverbModuleParams* g_new[4]; static unsigned int g_fade[4], g_count[4]; static const CFloatCyclicBuffer* g_in[4];
static int g_feedbacks = 0; static const float* g_row[4]; static const float* g_blocks; static int g_blocksSame = 1;
void CFloatShortReverbModule::ProcessInput(CFloatShortReverbModuleParams* params, const CFloatShortReverbModuleParams* newParams, const CFloatCyclicBuffer* input,
    float* block, float* output, unsigned int count, unsigned int fade)
{ g_kind[g_calls] = 2; g_self[g_calls] = this; g_cur[g_calls] = params; g_new[g_calls] = newParams; g_in[g_calls] = input; g_fade[g_calls] = fade; g_count[g_calls] = count; g_out[g_calls] = output; g_block[g_calls++] = block; block[0] = output[0] * 2; }
void CFloatShortReverbModule::ProcessInput(const CFloatShortReverbModuleParams* params, const CFloatCyclicBuffer* input, float* block, float* output, unsigned int count)
{ g_kind[g_calls] = 1; g_self[g_calls] = this; g_cur[g_calls] = params; g_in[g_calls] = input; g_count[g_calls] = count; g_out[g_calls] = output; g_block[g_calls++] = block; block[0] = output[0]; }
void CFloatShortReverbModule::ProcessCrossfeed(const float* blocks, const float* feedback, const float* row, unsigned int count)
{
    if (g_feedbacks && blocks != g_blocks) g_blocksSame = 0;
    if (count != 64) g_blocksSame = 0;
    g_blocks = blocks; g_row[g_feedbacks++] = row;
    const_cast<float*>(feedback)[0] += blocks[0] * row[0] + blocks[128] * row[1] + blocks[256] * row[2] + blocks[384] * row[3];
}
int main()
{
    static CFloatShortReverbParams current, target;
    CFloatCyclicBuffer history; history.m_pBase = 0; history.m_uiLength = 0; history.m_uiWriteCursor = 0;
    float out0[1] = { 1.0f }, out1[1] = { 3.0f };
    float* outputs[2] = { out0, out1 };
    float feedback[1] = { 0.0f };
    static double store[sizeof(CFloatShortReverb) / 8 + 1];
    CFloatShortReverb& reverb = *reinterpret_cast<CFloatShortReverb*>(store);
    reverb.m_uiNumOutputs = 2;
    for (int i = 0; i < 4; ++i) reverb.m_shortReverbModule[i].m_iMyFaderToken = 10 + i;
    reverb.Process(&current, &target, &history, feedback, outputs, 12, 64, 7);    // module 2 is the one fading
    if (g_calls != 4 || g_feedbacks != 4 || !g_blocksSame) return fail();
    for (int i = 0; i < 4; ++i) {
        if (g_kind[i] != (i == 2 ? 2 : 1) || g_out[i] != outputs[i % 2] || g_cur[i] != &current.m_aShortRvb[i] || g_self[i] != &reverb.m_shortReverbModule[i]) return fail();
        if (g_block[i] != g_blocks + 128 * i || g_row[i] != sc_fDefaultShortReverbCrossfeedGainMatrix[i] || g_in[i] != &history || g_count[i] != 64) return fail();
    }
    if (g_new[2] != &target.m_aShortRvb[2] || g_fade[2] != 7) return fail();
    // blocks: 1, 3, 2*1, 3 -> sum over rows of row . blocks
    float expect = 0.0f; const float b[4] = { 1, 3, 2, 3 };
    for (int r = 0; r < 4; ++r) for (int c = 0; c < 4; ++c) expect += sc_fDefaultShortReverbCrossfeedGainMatrix[r][c] * b[c];
    if (!nearly(feedback[0], expect)) return fail();
    std::printf("00c75e90_TEST PASS\n");
    return 0;
}
