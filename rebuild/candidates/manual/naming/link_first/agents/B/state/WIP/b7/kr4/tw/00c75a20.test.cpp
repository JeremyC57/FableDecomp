// Behaviour test for 0x00C75A20 CFloatLongReverb::Process -- three input filters, a cleared output, then both modules over their input; the row's own source is compiled in
#include <cstdio>
#include <cstring>
#define private public                      // the checks read the members of the shared classes
#define protected public
#include "../src/compiled/00/c7/CFloatLongReverb_Process_00c75a20.cpp"
#undef private
#undef protected
static int fail() { std::printf("00c75a20_TEST FAIL\n"); return 1; }
static unsigned int g_gainCalls[8]; static int g_gains = 0;
static const float* g_stageInput[4]; static const CFloatLongReverbModuleParams* g_stageParams[4]; static const CFloatCyclicBuffer* g_stageBuffer[4]; static int g_stages = 0;
static bool g_outputClearAtStage = true, g_filterArgs = true;
static const CFloatLongReverbParams* g_params; static CFloatCyclicBuffer* g_buffer;
void CFloatLongReverb::ProcessInputFilter(unsigned int index, const CFloatLongReverbParams* params, CFloatCyclicBuffer* buffer, unsigned int count)
{ g_gainCalls[g_gains++] = index; if (params != g_params || buffer != g_buffer || count != 4) g_filterArgs = false; }
void CFloatLongReverbModule::Process(const CFloatLongReverbModuleParams* params, const CFloatCyclicBuffer* buffer, float* output, float* input, unsigned int count)
{
    if (g_stages == 0) for (unsigned int k = 0; k < count; ++k) if (output[k] != 0.0f) g_outputClearAtStage = false;
    g_stageParams[g_stages] = params; g_stageBuffer[g_stages] = buffer; g_stageInput[g_stages++] = input;
    for (unsigned int k = 0; k < count; ++k) output[k] += input[k];
}
int main()
{
    static CFloatLongReverbParams params; CFloatCyclicBuffer buffer; g_params = &params; g_buffer = &buffer;
    float in0[4] = { 1, 2, 3, 4 }, in1[4] = { 10, 20, 30, 40 };
    float* inputs[2] = { in0, in1 };
    float out[6] = { 9, 9, 9, 9, 9, 9 };
    static double cstore[sizeof(CReverbConstants) / 8 + 1], store[sizeof(CFloatLongReverb) / 8 + 1];
    CReverbConstants& constants = *reinterpret_cast<CReverbConstants*>(cstore); constants.m_uiNumOutputs = 2; constants.m_uiSamplesPerSecond = 48000;
    CFloatLongReverb& reverb = *reinterpret_cast<CFloatLongReverb*>(store);
    reverb.m_pRvbConstants = &constants;
    reverb.Process(&params, &buffer, out, inputs, 4);
    if (g_gains != 3 || g_gainCalls[0] != 0 || g_gainCalls[1] != 1 || g_gainCalls[2] != 2 || !g_filterArgs) return fail();
    if (g_stages != 2 || g_stageInput[0] != in0 || g_stageInput[1] != in1 || !g_outputClearAtStage) return fail();
    if (g_stageParams[0] != &params.m_aLongRvb[0] || g_stageParams[1] != &params.m_aLongRvb[1] || g_stageBuffer[0] != &buffer || g_stageBuffer[1] != &buffer) return fail();
    for (int k = 0; k < 4; ++k) if (out[k] != in0[k] + in1[k]) return fail();
    if (out[4] != 9 || out[5] != 9) return fail();
    constants.m_uiNumOutputs = 1; g_stages = 0; g_gains = 0;     // mono: both modules read input 0
    reverb.Process(&params, &buffer, out, inputs, 4);
    if (g_stageInput[0] != in0 || g_stageInput[1] != in0) return fail();
    for (int k = 0; k < 4; ++k) if (out[k] != 2 * in0[k]) return fail();
    std::printf("00c75a20_TEST PASS\n");
    return 0;
}
