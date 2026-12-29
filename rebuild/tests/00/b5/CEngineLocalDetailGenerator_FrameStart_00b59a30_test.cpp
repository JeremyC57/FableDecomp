// Behaviour test for 0x00B59A30: CEngineLocalDetailGenerator::FrameStart(params)
// Local detail off; frames with and without the off-tick flag; maps with and without a cache; the time limit is the clock plus the allowed time; the camera position is kept, as it was before the caches ran.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, const void* params);
#pragma comment(linker, "/alternatename:@Function@12=?FrameStart@CEngineLocalDetailGenerator@@UAEXABVCEngineComponentParams@@@Z")
#define LISTAT 0x2c
static char g_lists[64], g_nodes[3][12], g_maps[3][8]; static int g_caches[3], g_unused; static float g_camera[24]; extern "C" { void* g_listsPointer = g_lists; void* g_cameraPointer = g_camera; }
static int IndexOf(void* cache) { return (int)((int*)cache - g_caches); }
static void SetUp(int count, int holes)
{
    char* head = g_nodes[2]; char* list = g_lists + LISTAT; At<void*>(list, 0) = head; char* last = head;
    for (int i = 0; i < count; ++i) { At<void*>(last, 0) = g_nodes[i]; last = g_nodes[i]; At<void*>(last, 8) = g_maps[i]; At<void*>(g_maps[i], 4) = holes >> i & 1 ? 0 : (void*)&g_caches[i]; }
    At<void*>(last, 0) = head;
}
static char g_self[0x80], g_params[0x80];
extern "C" double __cdecl Clock() { return 10.0; }
extern "C" int __fastcall Update(void* self, void*, double time) { CHECK(time == 10.5); g_camera[22] = 77.0f; Log(IndexOf(self) ? "update1" : "update0"); return 1; }
extern "C" void __fastcall Render(void* self, void*, const void* camera, float distance) { CHECK(camera == g_camera && distance == 0.0f); g_camera[21] = 88.0f; Log(IndexOf(self) ? "render1" : "render0"); }
#pragma comment(linker, "/alternatename:?Update@CLocalDetailCacheMap@@QAE_NN@Z=@Update@16")
#pragma comment(linker, "/alternatename:?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z=@Render@16")
#pragma comment(linker, "/alternatename:?GFGetFastSubFrameTimer@@YINXZ=_Clock")
#pragma comment(linker, "/alternatename:?GPEngineWorldMap@NEngineInternal@@3PAVCEngineWorldMap@@A=_g_listsPointer")
#pragma comment(linker, "/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_g_cameraPointer")
static void Run(bool enabled, bool offTick)
{
    memset(g_self, 0x5A, sizeof g_self); At<float>(g_self, 0x30) = 0.5f; g_self[0x34] = enabled; memset(g_params, 0x5A, sizeof g_params); g_params[0x7c] = offTick; g_camera[21] = 1.0f; g_camera[22] = 2.0f; g_camera[23] = 3.0f; Function(g_self, 0, g_params);
    if (enabled) CHECK(At<float>(g_self, 0x18) == 1.0f && At<float>(g_self, 0x1c) == 2.0f && At<float>(g_self, 0x20) == 3.0f); else CHECK(At<long>(g_self, 0x18) == 0x5A5A5A5A && At<long>(g_self, 0x20) == 0x5A5A5A5A);
    CHECK(At<long>(g_self, 0x14) == 0x5A5A5A5A && At<long>(g_self, 0x24) == 0x5A5A5A5A);
}
int main()
{
    SetUp(2, 0); Run(false, true); EXPECT(""); Run(true, true); EXPECT("update0 update1 render0 render1 "); Run(true, false); EXPECT("render0 render1 ");
    SetUp(2, 1); Run(true, true); EXPECT("update1 render1 "); SetUp(1, 1); Run(true, true); EXPECT(""); SetUp(0, 0); Run(true, true); EXPECT("");
    printf(g_fails ? "00b59a30_TEST FAIL\n" : "00b59a30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
