// Behaviour test for 0x00A0B0A0: CRenderManagerCore::SetViewTransform(matrix) -- gives the device the 3 by 4 matrix as a 4 by 4 one
// The fourth column is 0, 0, 0, 1; the device gets it as the view transform (2).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* manager, void* edx, const float* matrix);
#pragma comment(linker, "/alternatename:@Function@12=?SetViewTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z")
static char g_manager[0x3D00]; static void* g_deviceTable[60]; static void* g_device[1]; static float g_got[16]; static int g_calls;
static long __stdcall SetTransform(void* device, long state, const float* matrix) { ++g_calls; CHECK(device == g_device && state == 2); memcpy(g_got, matrix, sizeof g_got); return 0; }
static void __stdcall Wrong(void*) { CHECK(false); }
int main()
{
    for (int i = 0; i < 60; ++i) g_deviceTable[i] = (void*)Wrong; g_deviceTable[0xB0 / 4] = (void*)SetTransform; g_device[0] = g_deviceTable; At<void*>(g_manager, 0x3CF0) = g_device;
    for (int seed = 0; seed < 20; ++seed) {
        float matrix[12], want[16]; for (int i = 0; i < 12; ++i) matrix[i] = (i + 1) * 1.25f - seed * 3; for (int row = 0; row < 4; ++row) { for (int k = 0; k < 3; ++k) want[row * 4 + k] = matrix[row * 3 + k]; want[row * 4 + 3] = row == 3 ? 1.0f : 0.0f; }
        g_calls = 0; memset(g_got, 0x5A, sizeof g_got); Function(g_manager, 0, matrix); CHECK(g_calls == 1 && !memcmp(want, g_got, sizeof want));
    }
    printf(g_fails ? "00a0b0a0_TEST FAIL\n" : "00a0b0a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
