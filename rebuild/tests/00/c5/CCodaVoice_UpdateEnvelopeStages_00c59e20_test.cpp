// Behaviour test for 0x00C59E20 CCodaVoice::UpdateEnvelopeStages: links the row's object. One step of the level envelope: delay, attack, hold, decay, sustain, with the stage in the bits 0x5E of the status.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?CalcExpDelta@CSalBaseVoice@@KAMMM@Z=_ExpDelta")
#pragma comment(linker, "/alternatename:?CalcLinearDelta@CSalBaseVoice@@KAMMMM@Z=_LinearDelta")
#pragma comment(linker, "/alternatename:?TimeToFrames@CSalBaseVoice@@KAHM@Z=_Frames")
#pragma comment(linker, "/alternatename:@StepRow@16=?UpdateEnvelopeStages@CCodaVoice@@QAE_NPBUSEnvelopeParams@@_N@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Env { float delay, attack, hold, decay, sustain, release; };
struct Voice { char pad00[0x28]; unsigned int status, params; float gain, delta; int frames; char pad3c[0x1c]; };
extern "C" bool __fastcall StepRow(Voice* self, int, const Env* env, bool recompute);
static Env g_env = { 0.2f, 0.4f, 0.1f, 1.5f, 0.3f, 0.5f }; static int g_time, g_linear, g_exp;
extern "C" {
int __cdecl Frames(float seconds) { WANT(seconds == g_env.hold); ++g_time; return 1; }
float __cdecl LinearDelta(float from, float to, float seconds) { WANT(from == 0.0f && to == 1.0f && seconds == g_env.attack); ++g_linear; return 0.25f; }
float __cdecl ExpDelta(float from, float seconds) { WANT(from == 1.0f && seconds == g_env.decay); ++g_exp; return 0.5f; }
}
static Voice g_voice;
static bool Step(bool recompute) { return StepRow(&g_voice, 0, &g_env, recompute); }
static bool Is(unsigned int stage, float gain, int frames) { return g_voice.status == (0x80000021u | stage) && g_voice.gain == gain && g_voice.frames == frames; }
static bool Calls(int time, int linear, int exponential) { bool same = g_time == time && g_linear == linear && g_exp == exponential; g_time = g_linear = g_exp = 0; return same; }
int main()
{
    g_voice.status = 0x80000021u; g_voice.params = 0x1234; g_voice.frames = 2;
    WANT(!Step(false) && Is(0, 0.0f, 1)); WANT(!Step(true) && Is(0, 0.0f, 0) && Calls(0, 0, 0));       // the delay counts down
    WANT(Step(false) && Is(2, 0.25f, -1) && Calls(0, 1, 0));                                           // the attack begins in the same step
    WANT(Step(true) && Is(2, 0.5f, -1) && Calls(0, 1, 0)); WANT(Step(false) && Is(2, 0.75f, -1) && Calls(0, 0, 0));
    WANT(Step(false) && Is(4, 1.0f, 1) && Calls(1, 0, 0));                                             // full level: hold
    WANT(!Step(true) && Is(4, 1.0f, 0) && Calls(0, 0, 0));
    WANT(Step(false) && Is(8, 0.5f, -1) && Calls(0, 0, 1));                                            // the decay begins in the same step
    WANT(Step(true) && Is(8, 0.25f, -1) && Calls(0, 0, 1));
    WANT(Step(false) && Is(0x10, 0.3f, -1) && Calls(0, 0, 0));                                         // under the sustain level: it is taken
    WANT(!Step(false) && !Step(true) && Is(0x10, 0.3f, -1));
    g_env.sustain = 0.6f; WANT(!Step(false) && Is(0x10, 0.3f, -1)); WANT(Step(true) && Is(0x10, 0.6f, -1) && Calls(0, 0, 0));
    g_env.sustain = 0.5f; g_voice.status = 0x80000029u; g_voice.gain = 0.50001f; WANT(Step(false) && Is(0x10, 0.5f, -1));      // less than 1/32768 above it
    g_voice.status = 0x80000029u; g_voice.gain = 0.5625f; g_voice.delta = 0.5f; WANT(Step(false) && Is(8, 0.28125f, -1));
    g_voice.status = 0x80000061u; WANT(!Step(true) && Is(0x40, 0.28125f, -1) && Calls(0, 0, 0));       // released: nothing
    WANT(!StepRow(&g_voice, 0, 0, false) && Is(0x40, 0.28125f, -1)); WANT(StepRow(&g_voice, 0, 0, true) && Is(0x40, 1.0f, -1) && Calls(0, 0, 0));
    WANT(g_voice.params == 0x1234);
    printf(g_bad ? "00c59e20_TEST FAIL\n" : "00c59e20_TEST PASS\n");
    return g_bad ? 1 : 0;
}
