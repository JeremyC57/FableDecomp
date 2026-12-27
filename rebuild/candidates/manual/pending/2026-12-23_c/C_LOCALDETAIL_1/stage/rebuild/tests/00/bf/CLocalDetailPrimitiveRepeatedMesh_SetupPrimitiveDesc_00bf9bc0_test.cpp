// Behaviour test for 0x00BF9BC0: CLocalDetailPrimitiveRepeatedMesh::SetupPrimitiveDesc() -- the description of the repeated mesh
// It links the row's own object. Expected from the code of Fable.exe: the fields of the primitive and of its type as listed below; the flags are 100, or 8100 with landscape normal lighting; the wind scale is the wind factor of the type times the object scale.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* primitive, void* edx, void* result);
#pragma comment(linker, "/alternatename:@Function@12=?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ")
int main()
{
    // offset in the description <- offset in the primitive, or in the type with 1000 added
    static const int moved[][2] = { { 0x00, 0x1004 }, { 0x04, 0x38 }, { 0x08, 0x54 }, { 0x0C, 0x3C }, { 0x10, 0x44 }, { 0x14, 0x08 }, { 0x18, 0x0C }, { 0x1C, 0x10 }, { 0x20, 0x14 }, { 0x24, 0x18 }, { 0x28, 0x1C },
        { 0x2C, 0x20 }, { 0x30, 0x24 }, { 0x34, 0x28 }, { 0x38, 0x2C }, { 0x3C, 0x1020 }, { 0x40, 0x1024 }, { 0x44, 0x4C }, { 0x48, 0x48 }, { 0x50, 0x1028 }, { 0x54, 0x102C }, { 0x60, 0x50 } };
    for (int light = 0; light < 2; ++light) for (int k = 0; k < 3; ++k) {
        static char primitive[0x60], before[0x60], type[0x60], result[0x70]; int i;
        for (i = 0; i < 0x18; ++i) { At<long>(primitive, i * 4) = 0x41000000 + i * 0x1111; At<long>(type, i * 4) = 0x42000000 + i * 0x2222; }
        At<void*>(primitive, 0x30) = type; At<float>(primitive, 0x38) = k * 1.5f; At<float>(type, 0x34) = 0.25f + k; At<bool>(type, 0x4D) = light != 0; memcpy(before, primitive, sizeof before); memset(result, 0xAB, sizeof result);
        CHECK(Function(primitive, 0, result) == result); CHECK(!memcmp(primitive, before, sizeof before));
        for (i = 0; i < (int)(sizeof moved / sizeof *moved); ++i) CHECK(At<long>(result, moved[i][0]) == (moved[i][1] >= 0x1000 ? At<long>(type, moved[i][1] - 0x1000) : At<long>(primitive, moved[i][1])));
        CHECK(At<unsigned long>(result, 0x4C) == (light ? 0x8100ul : 0x100ul)); CHECK(At<bool>(result, 0x58)); CHECK(At<unsigned long>(result, 0x5C) == 1); CHECK(At<float>(result, 0x64) == k * 1.5f * (0.25f + k)); CHECK(At<unsigned char>(result, 0x68) == 0xAB);
    }
    printf(g_fails ? "00bf9bc0_TEST FAIL\n" : "00bf9bc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
