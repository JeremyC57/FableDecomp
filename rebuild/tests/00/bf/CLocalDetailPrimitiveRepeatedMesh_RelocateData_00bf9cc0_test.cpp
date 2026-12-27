// Behaviour test for 0x00BF9CC0: CLocalDetailPrimitiveRepeatedMesh::RelocateData(id, old_block, new_block, size) -- the first of five pointers that lies in the old block moves to the new one
// It links the row's own object. Expected from the code of Fable.exe: the pointers at +50, +54, +44, +48 and +4C are asked in this order; only the first in [old, old + size) moves; then the renderer updates the primitive with a fresh description.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* primitive, void* edx, long id, void* old_block, void* new_block, long size);
#pragma comment(linker, "/alternatename:@Function@24=?RelocateData@CLocalDetailPrimitiveRepeatedMesh@@UAEXJPAX0J@Z")
static char g_renderer[0x400]; extern "C" void* g_current; void* g_current = g_renderer;      // NEngineInternal::GPPrimitiveRenderer
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_current")
static char g_primitive[0x60]; static void* g_desc;
extern "C" void* __fastcall Setup(void* primitive, void*, void* result) { Log("setup"); CHECK(primitive == g_primitive); memset(result, 0x5A, 0x68); return g_desc = result; }
#pragma comment(linker, "/alternatename:?SetupPrimitiveDesc@CLocalDetailPrimitiveRepeatedMesh@@AAE?AUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@XZ=@Setup@12")
extern "C" void __fastcall Update(void* renderer, void*, void* handle, void* desc) { Log("update"); CHECK(renderer == g_renderer && handle == g_primitive + 0x58 && desc == g_desc && At<unsigned char>(desc, 0x67) == 0x5A); }
#pragma comment(linker, "/alternatename:?UpdateRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z=@Update@16")
int main()
{
    static const int order[5] = { 0x50, 0x54, 0x44, 0x48, 0x4C }; const unsigned long old_block = 0x100000, new_block = 0x700040, size = 0x1000;
    static const unsigned long places[] = { 0, 0xFFFFF, 0x100000, 0x100800, 0x100FFF, 0x101000, 0xF0000000 };             // null, below, first, middle, last, behind, far
    for (int n = 0; n < 7 * 7 * 7 * 7 * 7 && g_fails < 20; ++n) {
        char want[0x60]; int i, k; memset(g_primitive, 0xAB, sizeof g_primitive);
        for (i = 0, k = n; i < 5; ++i, k /= 7) At<unsigned long>(g_primitive, order[i]) = places[k % 7];
        memcpy(want, g_primitive, sizeof want);
        for (i = 0; i < 5; ++i) { unsigned long p = At<unsigned long>(want, order[i]); if (p >= old_block && p < old_block + size) { At<unsigned long>(want, order[i]) = p - old_block + new_block; break; } }
        Function(g_primitive, 0, 9, (void*)old_block, (void*)new_block, size); CHECK(!memcmp(g_primitive, want, sizeof want)); EXPECT("setup update ");
    }
    printf(g_fails ? "00bf9cc0_TEST FAIL\n" : "00bf9cc0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
