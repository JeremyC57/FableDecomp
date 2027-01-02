// Behaviour test of 0x0066CCC0, CRegionMinimap::CRegionMinimap(), run on the row's own object.
// Expected from the code of Fable.exe: the surface at +0x24 gets its class table and two zeros, the texture at +0x34 two zeros, the vectors at +0x48 and +0x58 three zeros each; nothing else is written,
// not even the third member of the surface (+0x30). Slot 0 of the class table (0x0041C9C0) puts the table back, calls CSurface::Uninitialise once and frees the surface when bit 0 of the flag is set.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
typedef unsigned long D;
extern "C" void* __fastcall Construct(D* minimap);
#pragma comment(linker, "/alternatename:@Construct@4=??0CRegionMinimap@@QAE@XZ")
extern "C" void* const SurfaceTable[1];
#pragma comment(linker, "/alternatename:_SurfaceTable=??_7CSurface@@6B@")
static D g_memory[41]; static D* const g_minimap = g_memory + 8; static int g_undone, g_deleted;   // 0x64 bytes between two guards
extern "C" void __fastcall StubUninitialise(D* surface) { CHECK(surface == g_minimap + 9 && surface[0] == (D)SurfaceTable && !g_deleted); ++g_undone; surface[1] = 0x33; }
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@StubUninitialise@4")
extern "C" void Never() { Fail(__LINE__); }   // ~CTexture is in the object, and nothing here calls it
#pragma comment(linker, "/alternatename:?Uninitialise@CTexture@@QAEXXZ=_Never")
void __cdecl operator delete(void* p) { CHECK(p == g_minimap + 9 && g_undone == 1); ++g_deleted; }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
int main()
{
    int i; static const int zero[] = { 10, 11, 13, 14, 18, 19, 20, 22, 23, 24 }; D want[41];
    for (i = 0; i < 41; ++i) want[i] = 0x5A000000 + i;
    memcpy(g_memory, want, sizeof want);
    want[8 + 9] = (D)SurfaceTable; for (i = 0; i < 10; ++i) want[8 + zero[i]] = 0;
    char* level = (char*)_alloca(16); void* made = Construct(g_minimap); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(made == g_minimap); for (i = 0; i < 41; ++i) CHECK(g_memory[i] == want[i]); CHECK(!g_undone && !g_deleted);
    for (unsigned int flag = 0; flag < 8; ++flag) {
        Slot0 destroy = *(Slot0*)g_minimap[9]; g_minimap[9] = 0x1234; g_undone = g_deleted = 0; want[8 + 10] = 0x33;
        level = (char*)_alloca(16); made = destroy(g_minimap + 9, 0, flag); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(made == g_minimap + 9 && g_undone == 1 && g_deleted == (int)(flag & 1)); for (i = 0; i < 41; ++i) CHECK(g_memory[i] == want[i]);
    }
    printf(g_fails ? "0066ccc0_TEST FAIL\n" : "0066ccc0_TEST PASS\n"); return g_fails ? 1 : 0;
}
