// Behaviour test of 0x01229390, the exit function of the static `interpolated_theme` in CEnvironment::RenderUpdate, run on the object of 0x006B42F0.
// RenderUpdate itself registers the function: the test runs it up to the first Blend, where it leaves, and then calls what was registered.
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
typedef unsigned long D;
static jmp_buf g_leave; static int g_made, g_ended, g_registered, g_blends; static void* g_madeWhat; static void* g_endedWhat; static void (__cdecl* g_exit)();
extern "C" void* __fastcall MakeTheme(void* self) { ++g_made; g_madeWhat = self; return self; }
extern "C" void __fastcall EndTheme(void* self) { ++g_ended; g_endedWhat = self; }
extern "C" int __cdecl atexit(void (__cdecl* f)()) { if (g_made == 1 && !g_blends) { ++g_registered; g_exit = f; } return 0; }
extern "C" void __fastcall Blend(void*, D, void* result, void*, float) { ++g_blends; if (result != g_madeWhat) g_blends = 100; longjmp(g_leave, 1); }
extern "C" void __fastcall Update(void*, D, float) { }
extern "C" void* __fastcall MakeChannel(void* self) { return self; }
extern "C" void __fastcall EndChannel(void*) { }
extern "C" void __fastcall Resize(void*, D, D, void*) { }
extern "C" void __fastcall RenderUpdate(void* self, D, float fraction);
#define CHECK(c) do { if (!(c)) { ++fails; printf("not so: %s\n", #c); } } while (0)
int main()
{
    static D environment[0x1000]; int fails = 0;
    for (int run = 1; run <= 3; ++run) {   // the static is made and registered in the first run only
        if (!setjmp(g_leave)) { RenderUpdate(environment, 0, 0.5f); ++fails; printf("no Blend\n"); }
        CHECK(g_made == 1 && g_registered == 1 && g_ended == 0 && g_blends == run);
    }
    if (g_exit) g_exit();
    CHECK(g_ended == 1 && g_endedWhat == g_madeWhat && g_endedWhat && g_made == 1 && g_registered == 1);
    printf(fails ? "FAIL\n" : "01229390_TEST PASS\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:??1CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ=@EndTheme@4")
#pragma comment(linker, "/alternatename:??0CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ=@MakeTheme@4")
#pragma comment(linker, "/alternatename:?Blend@CBlendedEnvironmentTheme@NEnvironmentInternal@@QBEXAAV12@ABV12@M@Z=@Blend@20")
#pragma comment(linker, "/alternatename:?Update@CEnvironment@@QAEXM@Z=@Update@12")
#pragma comment(linker, "/alternatename:??0CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ=@MakeChannel@4")
#pragma comment(linker, "/alternatename:??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ=@EndChannel@4")
#pragma comment(linker, "/alternatename:?resize@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@QAEXIABUCThemeChannel@CIDrawEnvironmentParams@@@Z=@Resize@16")
#pragma comment(linker, "/alternatename:@RenderUpdate@12=?RenderUpdate@CEnvironment@@QAEXM@Z")
// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\n"); exit(1); }
#pragma comment(linker, "/alternatename:??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z=_Outside")
#pragma comment(linker, "/alternatename:??4?$vector@MV?$allocator@M@std@@@std@@QAEAAV01@ABV01@@Z=_Outside")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=_Outside")
#pragma comment(linker, "/alternatename:?GetRenderFrameInterpolatedDisplacementParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentDisplacementParameters@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetRenderFrameInterpolatedRadialBlurParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentRadialBlurParameters@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?GetRenderFrameInterpolatedScreenFilterParameters@CEnvironmentSpellEffectInterface@@QAE?AUCIDrawEnvironmentScreenFilterParameters@@M@Z=_Outside")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_Outside")
