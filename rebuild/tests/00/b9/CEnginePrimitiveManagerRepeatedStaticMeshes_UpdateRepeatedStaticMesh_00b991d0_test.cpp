// Behaviour test for 0x00B991D0: CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(handle, desc) -- the description goes into the primitive of the handle; the mesh and its textures start to load
// It links the row's own object. Expected from the code of Fable.exe: each field of the description goes to its place in the primitive, the fade as computed below; unless the renderer blocks on load, BeginLoading(0, false, false) and BeginLoadingTextures(1) run on the mesh.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[256];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* manager, void* edx, void* handle, void* desc);
#pragma comment(linker, "/alternatename:@Function@16=?UpdateRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAEXABVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z")
static char g_renderer[0x400]; extern "C" void* g_current; void* g_current = g_renderer;      // NEngineInternal::GPPrimitiveRenderer
#pragma comment(linker, "/alternatename:?GPPrimitiveRenderer@NEngineInternal@@3PAVCEnginePrimitiveRenderer@@A=_g_current")
static char g_mesh[4];
extern "C" void __fastcall BeginLoading(void* mesh, void*, unsigned long priority, bool wait, bool load_textures) { Log("load"); CHECK(mesh == g_mesh && !priority && !wait && !load_textures); }
#pragma comment(linker, "/alternatename:?BeginLoading@C3DMeshInfo@@QBEXK_N0@Z=@BeginLoading@20")
extern "C" void __fastcall BeginLoadingTextures(void* mesh, void*, int priority) { Log("textures"); CHECK(mesh == g_mesh && priority == 1); }
#pragma comment(linker, "/alternatename:?BeginLoadingTextures@C3DMeshInfo@@QBEXW4EBankLoadPriority@@@Z=@BeginLoadingTextures@12")
static bool Near(float a, float b) { float d = a - b; return d < 0.001f && d > -0.001f; }
int main()
{
    static const int moved[][2] = { { 0x00, 0x50 }, { 0x08, 0x8C }, { 0x0C, 0x54 }, { 0x4C, 0x0C }, { 0x54, 0x10 }, { 0x10, 0x98 }, { 0x04, 0x80 }, { 0x60, 0x9C }, { 0x64, 0xA0 }, { 0x48, 0x90 }, { 0x44, 0x94 },
        { 0x14, 0x58 }, { 0x18, 0x5C }, { 0x1C, 0x60 }, { 0x20, 0x64 }, { 0x24, 0x68 }, { 0x28, 0x6C }, { 0x2C, 0x70 }, { 0x30, 0x74 }, { 0x34, 0x78 }, { 0x38, 0x7C } };
    static const long alphas[] = { 0, 51, 128, 255 }; static const int computed[] = { 0x18, 0x84, 0x88 };
    for (int block = 0; block < 2; ++block) for (int a = 0; a < 4; ++a) {
        static char desc[0x68], primitive[0xB0], want[0xB0]; void* handle[2] = { 0, primitive }; int i;
        for (i = 0; i < 0x68 / 4; ++i) At<long>(desc, i * 4) = 0x41000000 + i * 0x1111; At<void*>(desc, 0) = g_mesh; At<float>(desc, 0x3C) = 40.0f; At<float>(desc, 0x40) = 90.0f; At<long>(desc, 0x50) = alphas[a];
        memset(primitive, 0xAB, sizeof primitive); memset(want, 0xAB, sizeof want); memset(g_renderer, 0xAB, sizeof g_renderer); At<bool>(g_renderer, 4) = block != 0;
        for (i = 0; i < (int)(sizeof moved / sizeof *moved); ++i) At<long>(want, moved[i][1]) = At<long>(desc, moved[i][0]);
        At<unsigned char>(want, 0x27) = 0xFF; At<unsigned char>(want, 0x28) = (unsigned char)alphas[a]; At<float>(want, 0x14) = 40.0f;
        Function(0, 0, handle, desc); if (block) EXPECT(""); else EXPECT("load textures ");
        float share = alphas[a] / 255.0f; CHECK(Near(At<float>(primitive, 0x18), (1 - share) * 90.0f + share * 40.0f)); CHECK(Near(At<float>(primitive, 0x84), -0.02f)); CHECK(Near(At<float>(primitive, 0x88), 1.8f));
        for (i = 0; i < 3; ++i) At<long>(want, computed[i]) = At<long>(primitive, computed[i]);
        for (i = 0; i < 0xB0; ++i) if (primitive[i] != want[i]) { ++g_fails; printf("offset %x\n", i); }
    }
    printf(g_fails ? "00b991d0_TEST FAIL\n" : "00b991d0 PASS\n");
    return g_fails ? 1 : 0;
}
