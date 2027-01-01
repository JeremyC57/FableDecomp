// Behaviour test for 0x00C25F40 CFader::Update: links the row's object. The ramped parameter goes on by the time step; the time at a zero output adds up and is 0 again with sound; the level goes down to 0 or up to 1 in its steps and then rests.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?Update@CRampedParam@@QAEXM@Z=@Ramp@12")
#pragma comment(linker, "/alternatename:@Row@4=?Update@CFader@@QAEXXZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Fader { float step, level; char param[0x34]; float silent, rate, up, down; long state; }; static float g_step; static int g_ramps;
static Fader g_fader; extern "C" void __fastcall Ramp(void* self, int, float step) { ++g_ramps; WANT(self == g_fader.param && step == g_step); }
extern "C" void __fastcall Row(Fader* self);
int main()
{
    static const float levels[6] = { 0.0f, 0.25f, 0.5f, 0.75f, 0.8125f, 1.0f };
    for (int value = 0; value < 5; ++value) for (int state = 0; state < 4; ++state) for (int l = 0; l < 6; ++l) {
        memset(&g_fader, 0, sizeof g_fader); static const float values[5] = { 0.0f, 0.5f, 6.28318531f, -6.28318531f, 3.125f }; *(float*)g_fader.param = values[value]; g_fader.param[0x30] = value > 1; bool sound = value == 1 || value == 4; /* an angle: a whole turn is 0 */ g_step = g_fader.step = 0.125f; g_fader.level = levels[l]; g_fader.silent = 2; g_fader.rate = 77; g_fader.up = 0.25f; g_fader.down = 0.5f; g_fader.state = state; g_ramps = 0;
        float level = levels[l]; long next = state; if (state == 0) { if (level > 0.5f) level -= 0.5f; else { level = 0; next = 2; } } if (state == 1) { if (1 - level > 0.25f) level += 0.25f; else { level = 1; next = 3; } }
        Row(&g_fader); WANT(g_ramps == 1 && g_fader.level == level && g_fader.state == next && g_fader.silent == (!sound || level == 0 ? (!sound || levels[l] == 0 ? 2.125f : 2.0f) : 0.0f) && g_fader.step == 0.125f && g_fader.rate == 77 && g_fader.up == 0.25f && g_fader.down == 0.5f);
    }
    printf(g_bad ? "00c25f40_TEST FAIL\n" : "00c25f40_TEST PASS\n");
    return g_bad ? 1 : 0;
}
