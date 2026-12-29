// Behaviour test for 0x00BDDA80: CQuadTreeElement::RenderUpdate(lod distance, camera, clip flags)
// The three ways out (no update needed, too far, clipped), the near and far distance of the sphere, the changed clip flags for the groups and for each child that is there. The children are seen through their own questions.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, float lod, const void* camera, unsigned long clip);
#pragma comment(linker, "/alternatename:@Function@20=?RenderUpdate@CQuadTreeElement@CLocalDetailCacheMap@@QAEXMABVCEngineCamera@@K@Z")
static char g_nodes[5][0x4c], g_groups[2][8]; static float g_camera[24]; static float g_fade; static unsigned long g_clip; static int g_generator, g_asked, g_drawn; extern "C" { void* g_generatorPointer = &g_generator; }
static int NodeOf(unsigned long mask) { return (int)(mask - 0x700); }
extern "C" float __fastcall Fade(void* self, void*, unsigned long mask, float distance) { CHECK(self == &g_generator); int node = NodeOf(mask); CHECK(node >= 0 && node < 5 && distance == 100.0f + node); g_asked |= 1 << node; return node ? 0.0f : g_fade; }
extern "C" int __fastcall Clip(void* self, void*, const float* centre, float radius, unsigned long* flags) { CHECK(self == g_camera && centre == (float*)(g_nodes[0] + 0x18) && radius == 2.0f && *flags == 0x15); *flags = g_clip; return 1; }
extern "C" void __fastcall Group(void* self, void*, const void* camera, float nearDistance, float farDistance, unsigned long clip, float lod) { CHECK(self == g_groups[g_drawn] && camera == g_camera && nearDistance == 11.0f && farDistance == 15.0f && clip == g_clip && lod == 7.0f); ++g_drawn; }
#pragma comment(linker, "/alternatename:?ModifyFadeDistanceForVideoOptions@CEngineLocalDetailGenerator@@QAEMKM@Z=@Fade@16")
#pragma comment(linker, "/alternatename:?ClipSphere@CEngineCamera@@QBE_NABVC3DVector@@MPAK@Z=@Clip@20")
#pragma comment(linker, "/alternatename:?RenderUpdate@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@MMKM@Z=@Group@28")
#pragma comment(linker, "/alternatename:?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A=_g_generatorPointer")
static void Run(int flags, float fade, unsigned long clip, int children)
{
    memset(g_nodes, 0, sizeof g_nodes); g_fade = fade; g_clip = clip; g_asked = g_drawn = 0;
    for (int i = 0; i < 5; ++i) { char* n = g_nodes[i]; At<unsigned long>(n, 0x30) = 0x700 + i; At<float>(n, 0x2c) = 100.0f + i; At<float>(n, 0x18) = 1000.0f; n[0x48] = 2; }
    char* n = g_nodes[0]; n[0x48] = (char)flags; At<float>(n, 0x18) = 13.0f; At<float>(n, 0x1c) = 24.0f; At<float>(n, 0x20) = 35.0f; At<float>(n, 0x24) = 2.0f;      // from the camera (10, 20, 23): (3, 4, 12), 13 away
    At<void*>(n, 4) = g_groups[0]; At<void*>(g_groups[0], 4) = g_groups[1]; At<void*>(g_groups[1], 4) = 0; for (int k = 0; k < 4; ++k) At<void*>(n, 8 + 4 * k) = children >> k & 1 ? g_nodes[k + 1] : 0;
    Function(n, 0, 7.0f, g_camera, 0x15);
}
int main()
{
    g_camera[21] = 10.0f; g_camera[22] = 20.0f; g_camera[23] = 23.0f;
    Run(0xFD, 50.0f, 1, 15); CHECK(g_asked == 0 && g_drawn == 0);                 // no update needed
    Run(2, 10.9f, 1, 15); CHECK(g_asked == 1 && g_drawn == 0);                    // nearest point 11 away, beyond the fade distance
    Run(2, 11.0f, 0x40, 15); CHECK(g_asked == 1 && g_drawn == 0);                 // clipped
    Run(2, 11.0f, 0xBF, 0); CHECK(g_asked == 1 && g_drawn == 2);
    for (int children = 0; children < 16; ++children) { Run(2, 50.0f, 0x22, children); CHECK(g_asked == (1 | children << 1) && g_drawn == 2); }
    printf(g_fails ? "00bdda80_TEST FAIL\n" : "00bdda80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
