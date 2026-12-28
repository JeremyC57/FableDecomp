// Behaviour test for 0x00A0AB50: CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(textures, count, first vertex, vertices, first index, triangles) -- binds the textures and draws
// Only a texture that is not bound yet goes to the device; the highest stage used is kept; then the render state and the draw call of a triangle list.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* manager, void* edx, void* const* const* textures, unsigned long count, unsigned long firstVertex, unsigned long vertices, unsigned long firstIndex, unsigned long triangles);
#pragma comment(linker, "/alternatename:@Function@32=?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z")
static char g_manager[0x3E00], g_d3d[8][4]; static void* g_deviceTable[90]; static void* g_device[1];
static void Note(const char* what, unsigned long a, long b) { sprintf(g_log + strlen(g_log), "%s(%lu,%ld) ", what, a, b); }
static long Number(const void* texture) { return texture ? ((const char*)texture - g_d3d[0]) / 4 : -1; }
static long __stdcall SetTexture(void* device, unsigned long stage, void* texture) { CHECK(device == g_device && At<void*>(g_manager, 0x3D00 + stage * 4) == texture); Note("texture", stage, Number(texture)); return 0; }
static long __stdcall DrawIndexedPrimitive(void* device, long type, long base, unsigned long firstVertex, unsigned long vertices, unsigned long firstIndex, unsigned long triangles)
{
    Log("draw"); CHECK(device == g_device && type == 4 && base == 0 && firstVertex == 11 && vertices == 22 && firstIndex == 33 && triangles == 44); return 0;
}
extern "C" void __fastcall RealiseRenderState(void* manager) { Log("state"); CHECK(manager == g_manager); }
static void __stdcall Wrong(void*) { CHECK(false); }
#pragma comment(linker, "/alternatename:?RealiseRenderState@CRenderStateManager@@QAEXXZ=@RealiseRenderState@4")
int main()
{
    for (int i = 0; i < 90; ++i) g_deviceTable[i] = (void*)Wrong; g_deviceTable[0x104 / 4] = (void*)SetTexture; g_deviceTable[0x148 / 4] = (void*)DrawIndexedPrimitive; g_device[0] = g_deviceTable;
    static void* handles[8][1]; void* const* textures[8]; for (int i = 0; i < 8; ++i) { handles[i][0] = g_d3d[i]; textures[i] = i == 2 ? 0 : handles[i]; }
    for (unsigned long count = 0; count <= 8; ++count) for (int bound = 0; bound < 256; bound += 17) for (long highest = -1; highest < 10; highest += 5) {
        static char want[sizeof g_manager]; memset(g_manager, 0x5A, sizeof g_manager); At<void*>(g_manager, 0x3CF0) = g_device; At<long>(g_manager, 0x3CB8) = highest;
        for (int i = 0; i < 8; ++i) At<void*>(g_manager, 0x3D00 + i * 4) = bound >> i & 1 ? (i == 2 ? 0 : g_d3d[i]) : g_d3d[(i + 1) % 8]; memcpy(want, g_manager, sizeof want); char expected[400] = "";
        for (unsigned long i = 0; i < count; ++i) { void* t = i == 2 ? 0 : g_d3d[i]; if (!(bound >> i & 1)) sprintf(expected + strlen(expected), "texture(%lu,%ld) ", i, Number(t)); At<void*>(want, 0x3D00 + i * 4) = t; if ((long)i + 1 > highest) At<long>(want, 0x3CB8) = i + 1; }
        strcat(expected, "state draw "); Function(g_manager, 0, textures, count, 11, 22, 33, 44); EXPECT(expected); CHECK(!memcmp(want, g_manager, sizeof want));
    }
    printf(g_fails ? "00a0ab50_TEST FAIL\n" : "00a0ab50_TEST PASS\n");
    return g_fails ? 1 : 0;
}
