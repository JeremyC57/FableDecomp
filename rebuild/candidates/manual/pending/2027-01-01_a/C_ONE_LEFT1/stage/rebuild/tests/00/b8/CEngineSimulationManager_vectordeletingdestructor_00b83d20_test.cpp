// Behaviour test for 0x00B83D20 CEngineSimulationManager's deleting destructor for the second base class: links the row's object. The object begins 4 bytes before. Its three lists are emptied and freed, each entry gives up its reference; then the second base class ends, then the first; the object itself is freed only with the flag.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@EndFirst@4")
#pragma comment(linker, "/alternatename:??1CEngineComponent@@UAE@XZ=@EndSecond@4")
#pragma comment(linker, "/alternatename:??_GCEngineSimulationManager@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameEnd@CEngineSimulationManager@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?FrameStart@CEngineSimulationManager@@UAEXABVCEngineComponentParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?GetConsoleEnableFunctionName@CEngineComponent@@UAE?AVCCharString@@XZ=_Never")
#pragma comment(linker, "/alternatename:?LoadNewScene@CEngineComponent@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?OnReleaseDefaultPoolResources@CEngineComponent@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?OnRestoreDefaultPoolResources@CEngineComponent@@UAE_NXZ=_Never")
#pragma comment(linker, "/alternatename:?PausedWorldFrameUpdate@CEngineSimulationManager@@UAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?PeekSceneFilterFlags@CEngineSimulationManager@@UBEKXZ=_Never")
#pragma comment(linker, "/alternatename:?PostLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?PreLayerRender@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?Render@CEngineComponent@@UAEXABVCEngineComponentRenderParams@@@Z=_Never")
#pragma comment(linker, "/alternatename:?WorldFrameUpdate@CEngineSimulationManager@@UAEX_N@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@12=??_ECEngineSimulationManager@@W3AEPAXI@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Primitive { void* const* Table; long References; }; struct Node { Node *Next, *Previous; Primitive* Item; }; static char g_self[0x40]; static int g_step, g_deleted, g_gone;
static void __fastcall Delete(Primitive* self) { WANT(self->References == 0); ++g_gone; } static void* const g_table[2] = { (void*)Never, (void*)Delete };
extern "C" void __fastcall EndFirst(void* self) { WANT(self == g_self && g_step++ == 1); }
extern "C" void __fastcall EndSecond(void* self) { WANT(self == g_self + 4 && g_step++ == 0 && Live() == 0); }
void __cdecl operator delete(void* p) { WANT(p == g_self && g_step == 2); ++g_deleted; }
extern "C" void* __fastcall Row(void* self, int, unsigned int flags);
int main()
{
    for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b) for (int c = 0; c < 3; ++c) for (unsigned int flags = 0; flags < 4; ++flags) {
        NewHeap(); const int n[3] = { a, b, c }; Primitive held[3]; int i, k, gone = 0; memset(g_self, 0x22, sizeof g_self);
        for (i = 0; i < 3; ++i) {
            Node* list = (Node*)malloc(12); list->Next = list->Previous = list; At<Node*>(g_self, 0x10 + 4 * i) = list; held[i].Table = g_table; held[i].References = i == 2 ? 3 : n[i]; gone += i < 2 && n[i];
            for (k = 0; k <= n[i]; ++k) { Node* node = (Node*)malloc(12); node->Item = k < n[i] ? held + i : 0; node->Next = list; node->Previous = list->Previous; list->Previous->Next = node; list->Previous = node; }
        }
        g_step = g_deleted = g_gone = 0; WANT(Row(g_self + 4, 0, flags) == g_self); WANT(g_step == 2 && g_deleted == (int)(flags & 1) && Live() == 0 && !g_wrong && g_gone == gone && held[2].References == 3 - c && At<long>(g_self, 0xC) == 0x22222222);
    }
    printf(g_bad ? "00b83d20_TEST FAIL\n" : "00b83d20_TEST PASS\n");
    return g_bad ? 1 : 0;
}
