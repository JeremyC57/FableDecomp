// Behaviour test for 0x00B9D8E0: CEngineInternalPrimitiveStaticMesh::Update(primitive, flags) -- mesh, size in hundredths, colours, effect and theme are taken over and the matrix is made from them
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_self[0xC0], g_from[0x90];
extern "C" void __fastcall SetFade(void* self, void*, float start) { CHECK(self == g_self && start == 77.5f); Log("fade"); }
#pragma comment(linker, "/alternatename:?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z=@SetFade@12")
extern "C" { char* g_manager; } static char g_managerData[0x20], g_bank[4], g_mesh[4]; static float g_size, g_scale;
extern "C" void* __fastcall PeekMesh(void* self, void*, unsigned long index) { CHECK(self == g_bank && index == 4321); Log("mesh"); return g_mesh; }
extern "C" void __fastcall MakeMatrix(void* matrix, void* place, void* turn, float scale) { CHECK(matrix == g_self + 0x70 && place == g_from + 0x10 && turn == g_from + 0x24 && scale == g_scale); Log("matrix"); }
struct Effect { void** Table; long Count; }; static Effect g_effect[2]; static void* g_table[4];
static void __fastcall DeleteEffect(Effect* effect) { CHECK(effect == &g_effect[0]); Log("gone"); }
#pragma comment(linker, "/alternatename:?GPResourceManager@NEngineInternal@@3PAVCEngineResourceManager@@A=_g_manager")
#pragma comment(linker, "/alternatename:?PeekStaticMesh@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z=@PeekMesh@12")
#pragma comment(linker, "/alternatename:?CalcObjectMatrix@CEngineInternalPrimitiveMeshBase@@SIXAAVCMatrix3x4@@ABVC3DVector@@ABVCRightHandedSet@@M@Z=@MakeMatrix@16")
extern "C" void __fastcall Function(void* self, void*, const void* primitive, unsigned long flags);
#pragma comment(linker, "/alternatename:@Function@16=?Update@CEngineInternalPrimitiveStaticMesh@@UAEXABVCEnginePrimitive@@K@Z")

int main()
{
    g_manager = g_managerData; At<void*>(g_managerData, 0x10) = g_bank; g_table[1] = (void*)DeleteEffect;
    for (int k = 0; k < 2 * 3 * 4 * 3; ++k) {
        int had = k / 2 % 3, gets = k / 6 % 3, i; g_size = 12.5f * (k + 1); g_scale = g_size * 0.01f; if (k / 6 == 9) gets = 1;       // had: nothing, the last holder, one of two; gets: nothing, another effect, the same one
        for (i = 0; i < (int)sizeof g_from; ++i) g_from[i] = (char)(i * 3 + k); memset(g_self, k & 1 ? 0x5A : 0xA5, sizeof g_self); g_self[0x38] = 0; for (i = 0; i < 2; ++i) { g_effect[i].Table = g_table; g_effect[i].Count = i ? 5 : had; }
        if (gets == 2 && !had) gets = 1; At<void*>(g_self, 0x68) = had ? &g_effect[0] : 0; Effect* next = gets == 0 ? 0 : gets == 1 ? &g_effect[1] : &g_effect[0]; At<void*>(g_from, 0x3C) = next; At<long>(g_from, 0xC) = 4321; At<float>(g_from, 0x1C) = g_size; At<float>(g_from, 0x20) = 77.5f;
        char want[sizeof g_self]; memcpy(want, g_self, sizeof want); At<long>(want, 0xC) = 0x1234 + k; At<void*>(want, 0x50) = At<void*>(want, 0x54) = g_mesh; At<float>(want, 0x58) = g_scale; want[0x27] = g_from[0x48]; memcpy(want + 0x5C, g_from + 0x44, 4); want[0x60] = g_from[0x4A]; At<void*>(want, 0x68) = next; memcpy(want + 0x6C, g_from + 0x40, 4); want[0x34] |= 4;
        Function(g_self, 0, g_from, 0x1234 + k); EXPECT(had == 1 && gets != 2 ? "mesh gone matrix fade " : "mesh matrix fade "); CHECK(!memcmp(want, g_self, sizeof want)); CHECK(g_effect[0].Count == (gets == 2 || !had ? had : had - 1) && g_effect[1].Count == (gets == 1 ? 6 : 5));
    }
    printf(g_fails ? "00b9d8e0_TEST FAIL\n" : "00b9d8e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
