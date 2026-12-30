// Behaviour test for 00c44ab0 CAmbientEmitter::GetAdjustedVolume: the row's own unit is included below (no pasted copy, RULINGS Q4 A4.4 form) with
// fixture bodies for its out-of-line callees. It checks the voice record is built by the shared CPKVoiceParams constructor (head object and
// position constructed once, gain / pitch 1.0f, the zeroed fields), filled by the definition's ApplyTo(record, false, false), and that the
// override's GetGainSendFaders(0) result and GetVolume reach CAudioParamBlock::GetGain at the end of the owner chain, whose gain is returned.
#include <cstdio>
#include "../src/compiled/00/c4/CAmbientEmitter_Initialize_00c44ab0.cpp"

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; printf("check failed line %d\n", __LINE__); } } while (0)
static int g_head = 0, g_pos = 0;
CSoundPlayParameters::CSoundPlayParameters() {}   // the override's record (0x00C1BD10), constructed by the fixture below
CSoundPlayParameterOverride::CSoundPlayParameterOverride() { ++g_head; WhichParams = 0; WhichGainSendFaders = 0; WhichPitchSendFaders = 0; }
CSoundPosition::CSoundPosition() { ++g_pos; }
static CPKVoiceParams* g_rec = 0; static int g_alt = -1, g_range = -1; static bool g_fresh = false;
CPKVoiceParams& CAmbientDef::ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange)
{
    g_rec = &params; g_alt = alternate; g_range = withRange;
    g_fresh = params.EmitterId == 0 && params.UserData == 0 && params.Gain == 1.0f && params.Pitch == 1.0f && params.Is3D == 0 &&
              params.Pan == 0.0f && params.WhichCallbacks == 0;
    params.Overrides.WhichGainSendFaders = 0x5;
    return params;
}
static int g_faderArg = -1;
unsigned short CSoundPlayParameterOverride::GetGainSendFaders(unsigned short original) const { g_faderArg = original; return (unsigned short)(WhichGainSendFaders | 0x100); }
static int g_volumeCalls = 0;
float CAmbientEmitter::GetVolume() const { ++g_volumeCalls; return 0.75f; }
static float g_turn = 0; static unsigned short g_pressed = 0; static const CAudioParamBlock* g_target = 0;
float CAudioParamBlock::GetGain(float turn, unsigned short pressed) const { g_target = this; g_turn = turn; g_pressed = pressed; return 0.375f; }
int main()
{
    static char target[sizeof(CAudioParamBlock)]; static CChain3 c3; c3.Params = (CAudioParamBlock*)target; static CChain2 c2; c2.m_p = &c3;
    static CChain1 c1; c1.m_p = &c2; static CChain0 c0; c0.m_p = &c1; static COwner owner; owner.m_p = &c0;
    static CAmbientDef def; CAmbientEmitter emitter; emitter.m_pOwner = &owner; emitter.Definition = &def;
    float gain = emitter.GetAdjustedVolume();
    CHECK(g_head == 1 && g_pos == 1); CHECK(g_rec != 0 && g_fresh); CHECK(g_alt == 0 && g_range == 0); CHECK(g_faderArg == 0);
    CHECK(g_volumeCalls == 1); CHECK(g_target == (CAudioParamBlock*)target); CHECK(gain == 0.375f); CHECK(g_turn == 0.75f); CHECK(g_pressed == 0x105);
    if (fails == 0) printf("00c44ab0_TEST PASS\n"); else printf("00c44ab0_TEST FAIL\n");
    return fails;
}
