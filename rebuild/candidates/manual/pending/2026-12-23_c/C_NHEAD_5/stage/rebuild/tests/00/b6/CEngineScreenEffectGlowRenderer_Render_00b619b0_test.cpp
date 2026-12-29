// Links the row's object: CEngineScreenEffectGlowRenderer::Render. Only while rendering is on (+8): values of the theme (+0xC), the back buffer, the glow, the glow texture for debugging (+0x218), the end.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
static char g_log[8192];                                             // what the row called, in order
static void Log(const char* format, ...) { va_list v; va_start(v, format); std::vsprintf(g_log + std::strlen(g_log), format, v); va_end(v); std::strcat(g_log, " "); }
#define EXPECT(text) do { if (std::strcmp(g_log, text)) { if (++g_bad < 20) std::printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, text); } g_log[0] = 0; } while (0)
extern "C" void __fastcall Row(void* self, int, const void* params);
#pragma comment(linker, "/alternatename:@Row@12=?Render@CEngineScreenEffectGlowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z")
static char g_self[0x220];
extern "C" void __fastcall Theme(void* self) { CHECK(self == g_self); Log("Theme"); }
#pragma comment(linker, "/alternatename:?SetValuesFromEnvironmentTheme@CEngineScreenEffectGlowRenderer@@AAEXXZ=@Theme@4")
extern "C" void __fastcall Capture(void* self) { CHECK(self == g_self); Log("Capture"); }
#pragma comment(linker, "/alternatename:?CaptureBackBuffer@CEngineScreenEffectGlowRenderer@@AAEXXZ=@Capture@4")
extern "C" void __fastcall Apply(void* self) { CHECK(self == g_self); Log("Apply"); }
#pragma comment(linker, "/alternatename:?ApplyGlow@CEngineScreenEffectGlowRenderer@@AAEXXZ=@Apply@4")
extern "C" void __fastcall Show(void* self) { CHECK(self == g_self); Log("Show"); }
#pragma comment(linker, "/alternatename:?ShowGlowTexture@CEngineScreenEffectGlowRenderer@@AAEXXZ=@Show@4")
extern "C" void __fastcall Finish(void* self) { CHECK(self == g_self); Log("Finish"); }
#pragma comment(linker, "/alternatename:?FinishWithDynamicTextures@CEngineScreenEffectGlowRenderer@@AAEXXZ=@Finish@4")
int main()
{
    int i;
    for (i = 0; i < 8; ++i) {
        static const char* const expected[4] = { "Capture Apply Finish ", "Theme Capture Apply Finish ", "Capture Apply Show Finish ", "Theme Capture Apply Show Finish " };
        std::memset(g_self, 0xFF, sizeof g_self); At<unsigned char>(g_self, 8) = i & 4 ? 1 : 0; At<unsigned char>(g_self, 0xC) = i & 1; At<long>(g_self, 0x218) = i & 2 ? 0x100 : 0; Row(g_self, 0, 0); EXPECT(i & 4 ? expected[i & 3] : "");
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b619b0_TEST PASS\n");
    return 0;
}
