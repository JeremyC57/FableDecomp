// Behaviour test for 0x00989BF0: CShaderRenderManager::UpdatePixelShaderConstants()
// Without a shader only the flag is cleared; else the constants that the shader names are gathered in its order and go to the device from register 0, unless there are none.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0x400]; static void* g_device[1]; static void* g_table[120]; static float g_values[20][4]; static long g_index[8]; static char g_shader[0x20]; static int g_calls;
static long __stdcall SetConstants(void* device, unsigned int first, const float* data, unsigned int count)
{
    ++g_calls; CHECK(device == g_device && first == 0 && count == At<unsigned int>(g_shader, 0x0C)); for (unsigned int i = 0; i < count; ++i) for (int j = 0; j < 4; ++j) CHECK(data[4 * i + j] == g_index[i] * 10.0f + j); return 0;
}
static void __stdcall Wrong(void*) { printf("unexpected call\n"); exit(1); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdatePixelShaderConstants@CShaderRenderManager@@AAEXXZ")
int main()
{
    int i, j; for (i = 0; i < 120; ++i) g_table[i] = (void*)Wrong; g_table[109] = (void*)SetConstants; g_device[0] = g_table; for (i = 0; i < 20; ++i) for (j = 0; j < 4; ++j) g_values[i][j] = i * 10.0f + j;
    At<void*>(g_self, 0x1D4) = g_device; At<void*>(g_self, 0x3CC) = g_values; At<void*>(g_shader, 0x10) = g_index; At<long>(g_self, 0x3D8) = -1; Function(g_self); CHECK(g_calls == 0 && At<long>(g_self, 0x3D8) == ~2); At<void*>(g_self, 0x1E4) = g_shader;
    for (int n = 0; n <= 8; ++n) { At<long>(g_shader, 0x0C) = n; for (i = 0; i < 8; ++i) g_index[i] = (7 * i + 3 * n) % 20; At<long>(g_self, 0x3D8) = 6 + n * 16; g_calls = 0; Function(g_self); CHECK(g_calls == (n > 0)); CHECK(At<long>(g_self, 0x3D8) == 4 + n * 16); }
    printf(g_fails ? "00989bf0_TEST FAIL\n" : "FABLETLC_UPDATE_PIXEL_SHADER_CONSTANTS_BEHAVIOR PASS\n");
    return g_fails ? 1 : 0;
}
