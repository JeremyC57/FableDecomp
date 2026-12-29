// Behaviour test for 0x00BDD930: CObjectCacheGroupCollection::RenderUpdate(camera, near, far, clip flags, lod distance)
// Every value of the flag byte at +0x36 (bit 0 counts); chains of 0 to 3 collections (+0x20, next +0xc); all five arguments at each call.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self, void*, const void* camera, float nearDistance, float farDistance, unsigned long clip, float lod);
#pragma comment(linker, "/alternatename:@Function@28=?RenderUpdate@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@MMKM@Z")
static char g_group[0x38], g_items[3][0x18]; static int g_camera, g_calls;
extern "C" void __fastcall Update(void* self, void*, const void* camera, float nearDistance, float farDistance, unsigned long clip, float lod) { CHECK(self == g_items[g_calls] && camera == &g_camera && nearDistance == 1.0f && farDistance == 2.0f && clip == 0x1234 && lod == 4.0f); ++g_calls; }
#pragma comment(linker, "/alternatename:?RenderUpdate@CObjectTypeCollection@CLocalDetailCacheMap@@QAEXABVCEngineCamera@@MMKM@Z=@Update@28")
int main()
{
    for (int count = 0; count < 4; ++count) for (int flags = 0; flags < 256; ++flags) {
        memset(g_group, 0x5A, sizeof g_group); memset(g_items, 0x5A, sizeof g_items); At<void*>(g_group, 0x20) = count ? g_items[0] : 0; for (int i = 0; i < count; ++i) At<void*>(g_items[i], 0xc) = i + 1 < count ? g_items[i + 1] : 0;
        g_group[0x36] = (char)flags; g_calls = 0; Function(g_group, 0, &g_camera, 1.0f, 2.0f, 0x1234, 4.0f); CHECK(g_calls == (flags & 1 ? count : 0));
    }
    printf(g_fails ? "00bdd930_TEST FAIL\n" : "00bdd930_TEST PASS\n");
    return g_fails ? 1 : 0;
}
