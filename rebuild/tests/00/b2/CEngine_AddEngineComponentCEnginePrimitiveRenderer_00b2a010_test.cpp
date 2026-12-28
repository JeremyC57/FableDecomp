// Behaviour test for 0x00B2A010, CEngine::AddEngineComponent<CEnginePrimitiveRenderer>. It links the row's object, the vector's growth included.
// Progress is shown once with the text; then the global pointer and the component know each other, the component (at +0x268 of the renderer) goes to the end of the engine's list, with room
// and without, and its console variable is set up.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Add@20=??$AddEngineComponent@VCEnginePrimitiveRenderer@@@CEngine@@AAEXPAVCEnginePrimitiveRenderer@@AAPAV1@E@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=@DisplayProgress@16")
#pragma comment(linker, "/alternatename:?SetGlobalComponentPointer@CEngineComponent@@QAEXPAPAX@Z=@SetGlobalComponentPointer@12")
#pragma comment(linker, "/alternatename:?SetupEnableConsoleVariable@CEngineComponent@@QAEXXZ=@SetupEnableConsoleVariable@4")

extern "C" void __fastcall Add(void* engine, int, void* component, void** global, unsigned int flag);

static bool g_bad; static void Check(bool good) { if (!good) g_bad = true; }
static char g_log[20]; static int g_n; static void Log(char c) { if (g_n < 19) g_log[g_n++] = c; g_log[g_n] = 0; }
static unsigned char g_engine[0x200], g_renderers[4][0x350]; static void* g_global; static int g_at; static void* g_string;
static void** Vector(int part) { return *(void***)(g_engine + 0x168 + 4 * part); }
extern "C" void* __fastcall StringConstructor(void** string, int, const char* text, long length) { Check(std::strcmp(text, "Engine: Add Engine Component") == 0 && length == -1); g_string = string; Log('s'); return string; }
extern "C" void __fastcall StringDestructor(void* string) { Check(string == g_string); Log('x'); }
extern "C" void __fastcall DisplayProgress(const void* text, unsigned int first, float progress, unsigned int second) { Check(text == g_string && (first & 0xff) == 0 && progress == -1.0f && (second & 0xff) == 0); Log('p'); }
extern "C" void __fastcall SetGlobalComponentPointer(void* component, int, void** address) { Check(component == g_renderers[g_at] + 0x268 && address == &g_global && g_global == g_renderers[g_at]); Log('g'); }   // the pointer is set by now
extern "C" void __fastcall SetupEnableConsoleVariable(void* component) { Check(component == g_renderers[g_at] + 0x268 && Vector(1) - Vector(0) == g_at + 1 && Vector(0)[g_at] == component); Log('v'); }   // the component stands in the list by now

int main()
{
    void* before = 0;
    for (g_at = 0; g_at < 4; ++g_at) {                                                       // the list grows at 0, 1 and 2 and has room at 3
        g_n = 0; g_log[0] = 0; if (g_at == 3) { before = Vector(0); Check(Vector(2) - Vector(0) == 4); }
        Add(g_engine, 0, g_renderers[g_at], &g_global, 0xff);
        Check(std::strcmp(g_log, "spxgv") == 0 && Vector(1) - Vector(0) == g_at + 1 && Vector(2) >= Vector(1));
        for (int i = 0; i <= g_at && Vector(0) + i < Vector(1); ++i) Check(Vector(0)[i] == g_renderers[i] + 0x268);      // the earlier ones have come along
    }
    Check(Vector(0) == before);
    if (g_bad) { std::printf("00b2a010_TEST FAIL\n"); return 1; }
    std::printf("00b2a010_TEST PASS\n"); return 0;
}
