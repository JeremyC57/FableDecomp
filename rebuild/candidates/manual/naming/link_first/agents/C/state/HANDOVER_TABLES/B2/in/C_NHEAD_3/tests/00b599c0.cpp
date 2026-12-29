// Behaviour test for 0x00B599C0: CEngineLocalDetailGenerator::LoadNewScene(params)
// Lists of 0 to 2 maps, with and without a local detail cache: all caches are updated first, without a time limit, then all are rendered from the engine camera.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" int __fastcall Function(void* self, void*, const void* params);
#pragma comment(linker, "/alternatename:@Function@12=?LoadNewScene@CEngineLocalDetailGenerator@@UAE_NABVCEngineComponentLoadNewSceneParams@@@Z")
#define LISTAT 0x2c
static char g_lists[64], g_nodes[3][12], g_maps[3][8]; static int g_caches[3], g_camera; extern "C" { void* g_listsPointer = g_lists; void* g_cameraPointer = &g_camera; }
static int IndexOf(void* cache) { return (int)((int*)cache - g_caches); }
static void SetUp(int count, int holes)
{
    char* head = g_nodes[2]; char* list = g_lists + LISTAT; At<void*>(list, 0) = head; char* last = head;
    for (int i = 0; i < count; ++i) { At<void*>(last, 0) = g_nodes[i]; last = g_nodes[i]; At<void*>(last, 8) = g_maps[i]; At<void*>(g_maps[i], 4) = holes >> i & 1 ? 0 : (void*)&g_caches[i]; }
    At<void*>(last, 0) = head;
}
extern "C" int __fastcall Update(void* self, void*, double time) { CHECK(time == (double)1.0e30f); Log(IndexOf(self) ? "update1" : "update0"); return 1; }
extern "C" void __fastcall Render(void* self, void*, const void* camera, float distance) { CHECK(camera == &g_camera && distance == 0.0f); Log(IndexOf(self) ? "render1" : "render0"); }
#pragma comment(linker, "/alternatename:?Update@CLocalDetailCacheMap@@QAE_NN@Z=@Update@16")
#pragma comment(linker, "/alternatename:?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z=@Render@16")
#pragma comment(linker, "/alternatename:?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A=_g_listsPointer")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_g_cameraPointer")
int main()
{
    SetUp(0, 0); CHECK((Function(0, 0, 0) & 0xFF) == 0); EXPECT("");
    SetUp(1, 0); CHECK((Function(0, 0, 0) & 0xFF) == 0); EXPECT("update0 render0 ");
    SetUp(2, 0); CHECK((Function(0, 0, 0) & 0xFF) == 0); EXPECT("update0 update1 render0 render1 ");
    SetUp(2, 1); CHECK((Function(0, 0, 0) & 0xFF) == 0); EXPECT("update1 render1 ");
    SetUp(2, 2); CHECK((Function(0, 0, 0) & 0xFF) == 0); EXPECT("update0 render0 ");
    printf(g_fails ? "00b599c0_TEST FAIL\n" : "00b599c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
