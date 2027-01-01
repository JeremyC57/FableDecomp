// Behaviour test for 0x00D9FD80 CQ_MinionCampScript::CFadeinSummoner::PhaseMe: links the row's object. The alpha goes up to 0.85 and then down to 0 by the step of GetAlphaChange; at each end the way turns; nothing happens while the thread ends.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?GetAlphaChange@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEMXZ=@Step@4")
#pragma comment(linker, "/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=@Ending@4")
#pragma comment(linker, "/alternatename:@PhaseRow@4=?PhaseMe@CFadeinSummoner@CQ_MinionCampScript@NScript@@AAEXXZ")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Game { void** vft; }; struct Fade { void* vft; Game* game; char me[0x14]; float alpha; long pad; bool top; char rest[3]; };
extern "C" void __fastcall PhaseRow(Fade* self);
static Fade g_f; static Game g_game; static bool g_ending; static float g_step, g_set; static int g_sets;
extern "C" { float __fastcall Step(Fade* f) { WANT(f == &g_f); return g_step; } bool __fastcall Ending(Fade* f) { WANT(f == &g_f); return g_ending; } }
static void __fastcall SetAlpha(Game* g, int, void* me, float alpha, bool now) { WANT(g == &g_game && me == g_f.me && now && alpha == g_f.alpha); g_set = alpha; ++g_sets; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
static void Run(bool top, float alpha, float step) { g_f.top = top; g_f.alpha = alpha; g_step = step; g_sets = 0; PhaseRow(&g_f); WANT(g_sets == (g_ending ? 0 : 1)); }
int main()
{
    static void* table[600]; for (int i = 0; i < 600; ++i) table[i] = (void*)NotASlot;
    table[0x7f8 / 4] = (void*)SetAlpha; g_game.vft = table; g_f.game = &g_game;
    Run(false, 0.25f, 0.5f); WANT(g_set == 0.75f && g_f.alpha == 0.75f && !g_f.top);
    Run(false, 0.5f, 0.5f); WANT(g_set == 1.0f && g_f.alpha > 0.8499f && g_f.alpha < 0.8501f && g_f.top);
    Run(true, 0.75f, 0.5f); WANT(g_set == 0.25f && g_f.alpha == 0.25f && g_f.top);
    Run(true, 0.25f, 0.25f); WANT(g_set == 0.0f && g_f.alpha == 0.0f && !g_f.top);
    Run(true, 0.25f, 0.75f); WANT(g_set == -0.5f && g_f.alpha == 0.5f && !g_f.top);
    g_ending = true; Run(false, 0.5f, 0.5f); WANT(g_f.alpha == 0.5f && !g_f.top); Run(true, 0.25f, 0.75f); WANT(g_f.alpha == 0.25f && g_f.top);
    printf(g_bad ? "00d9fd80_TEST FAIL\n" : "00d9fd80_TEST PASS\n");
    return g_bad ? 1 : 0;
}
