// Behaviour test for 0x00BDDD70: CLocalDetailCacheMap::Render(camera, lod_distance)
// Every value of the flag byte at +0x54: only bit 1 asks for the update; the quad tree at +0xc gets the distance, the camera and no clip flags.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, const void* camera, float distance);
#pragma comment(linker, "/alternatename:@Function@16=?Render@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@M@Z")
static char g_map[0x70]; static int g_camera; static int g_calls;
extern "C" void __fastcall Update(void* self, void*, float distance, const void* camera, unsigned long flags) { ++g_calls; CHECK(self == g_map + 0xc && distance == 1.5f && camera == &g_camera && flags == 0); }
#pragma comment(linker, "/alternatename:?RenderUpdate@CQuadTreeElement@CLocalDetailCacheMap@@QAEXMABVCEngineCamera@@K@Z=@Update@20")
int main()
{
    for (int flags = 0; flags < 256; ++flags) { g_map[0x54] = (char)flags; g_calls = 0; Function(g_map, 0, &g_camera, 1.5f); CHECK(g_calls == (flags >> 1 & 1)); }
    printf(g_fails ? "00bddd70_TEST FAIL\n" : "00bddd70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
