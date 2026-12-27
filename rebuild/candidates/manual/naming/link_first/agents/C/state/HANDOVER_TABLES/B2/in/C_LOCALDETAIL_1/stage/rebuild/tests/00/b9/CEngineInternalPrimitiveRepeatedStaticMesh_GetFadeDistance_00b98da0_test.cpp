// Behaviour test for 0x00B98DA0: CEngineInternalPrimitiveRepeatedStaticMesh::GetFadeDistance() const -- the two fade distances times the draw distance factor of repeated meshes
// It links the row's own object. Expected from the code of Fable.exe: the floats at +14 and +18 times the float at +88 of the renderer go to the result; the primitive stays.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* primitive, void* edx, float* result);
#pragma comment(linker, "/alternatename:@Function@12=?GetFadeDistance@CEngineInternalPrimitiveRepeatedStaticMesh@@UBE?AVCEngineFadeDistance@@XZ")
static char g_renderer[0x400]; extern "C" void* g_current; void* g_current = g_renderer;      // NEngineInternal::GPPrimitiveRenderer
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_current")
int main()
{
    static const float factors[] = { 0.0f, 0.5f, 1.0f, 1.25f, -2.0f }, distances[] = { 0.0f, 8.0f, 100.0f, 1000.5f };
    for (int f = 0; f < 5; ++f) for (int a = 0; a < 4; ++a) for (int b = 0; b < 4; ++b) {
        char primitive[0x40], before[0x40]; memset(primitive, 0xAB, sizeof primitive); At<float>(primitive, 0x14) = distances[a]; At<float>(primitive, 0x18) = distances[b]; memcpy(before, primitive, sizeof before);
        memset(g_renderer, 0xAB, sizeof g_renderer); At<float>(g_renderer, 0x88) = factors[f]; float result[4] = { -1, -1, -7, -7 };
        CHECK(Function(primitive, 0, result) == result); CHECK(result[0] == distances[a] * factors[f] && result[1] == distances[b] * factors[f] && result[2] == -7); CHECK(!memcmp(primitive, before, sizeof before));
    }
    printf(g_fails ? "00b98da0_TEST FAIL\n" : "00b98da0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
