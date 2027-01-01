// Behaviour test for 0x00B38890, on the row's own object -- PeekSceneData: copies the scene data at +0x0C once into the caller's place with the copy constructor 0x00B38600, returns that place, changes nothing.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[64];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_copies; static const void* g_from; static void* g_to;
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { ++g_copies; g_to = self; g_from = other; memcpy(self, other, 0x240); return self; }
extern "C" void* __fastcall Function(void* self, void*, void* result);
#pragma comment(linker, "/alternatename:??0CShadowRendererSceneData@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:@Function@12=?PeekSceneData@CEngineShadowRenderer@@QAE?BVCShadowRendererSceneData@@XZ")
int main()
{
    static unsigned char renderer[0x340], before[0x340], place[0x250]; for (int i = 0; i < 0x340; ++i) before[i] = renderer[i] = (unsigned char)(i * 7 + 3); memset(place, 0x5A, sizeof place);
    CHECK(Function(renderer, 0, place + 8) == place + 8); CHECK(g_copies == 1 && g_from == renderer + 0xc && g_to == place + 8); CHECK(memcmp(place + 8, before + 0xc, 0x240) == 0); CHECK(memcmp(renderer, before, sizeof renderer) == 0);
    for (int b = 0; b < 8; ++b) CHECK(place[b] == 0x5A && place[0x248 + b] == 0x5A);
    printf(g_fails ? "00b38890_TEST FAIL\n" : "00b38890_TEST PASS\n");
    return g_fails ? 1 : 0;
}
