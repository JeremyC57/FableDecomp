// Links the row's object: std::vector<pair<pair<long, long>, CEngineTextureDecal>>::_M_clear. The blends of every element are freed, then the storage; a vector without storage frees nothing.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
// malloc and free of this program: every block is written down, a wrong free is counted
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[4096]; static int g_count = 0, g_wrong = 0; static double g_room[65536]; static size_t g_used = 0;
extern "C" void* __cdecl malloc(size_t size)
{
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static bool IsBlock(const void* p, size_t size) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size == size; return false; }
struct Desc { unsigned long w[4]; };
struct Vec { char *first, *last, *end; };
struct Elem { long Key, Key2; long Texture, Id; Vec Blends; };
static void Make(Elem& e, unsigned long seed, int blends)
{
    int i; e.Key = seed + 7; e.Key2 = seed + 8; e.Texture = seed; e.Id = seed + 1; e.Blends.first = e.Blends.last = e.Blends.end = 0;
    if (blends) { e.Blends.first = (char*)malloc(blends * 16); e.Blends.last = e.Blends.end = e.Blends.first + blends * 16; }
    for (i = 0; i < blends * 4; ++i) ((unsigned long*)e.Blends.first)[i] = seed * 100 + i;
}
static bool Is(const Elem& e, unsigned long seed, int blends)        // the values of Make in a block of their own size
{
    int i; if (e.Key != (long)seed + 7 || e.Key2 != (long)seed + 8 || e.Texture != (long)seed || e.Id != (long)seed + 1) return false;
    if (e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end != e.Blends.last) return false;
    if (blends ? !IsBlock(e.Blends.first, blends * 16) : e.Blends.first != 0) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
extern "C" void __fastcall Row(Vec* self, int);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=?_M_clear@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@IAEXXZ")
int main()
{
    Vec v; Elem* e; int i, live; const int blends[4] = { 2, 0, 1, 3 };
    live = Live();
    for (i = 0; i < 5; ++i) {                                        // 0 .. 4 elements in a block for five
        int j; e = (Elem*)malloc(5 * sizeof(Elem));
        for (j = 0; j < i; ++j) Make(e[j], 10 * j, blends[j]);
        v.first = (char*)e; v.last = (char*)(e + i); v.end = (char*)(e + 5);
        Row(&v, 0);
        CHECK(Live() == live); CHECK(g_wrong == 0);
    }
    e = (Elem*)malloc(2 * sizeof(Elem)); Make(e[0], 10, 1); Make(e[1], 20, 1); live = Live();
    v.first = (char*)e; v.last = (char*)(e + 1); v.end = (char*)(e + 2);
    Row(&v, 0);                                                      // the element behind the end is not looked at
    CHECK(Live() == live - 2 && Is(e[1], 20, 1) && g_wrong == 0);
    v.first = v.last = v.end = 0; Row(&v, 0);
    CHECK(Live() == live - 2);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bef580_TEST PASS\n");
    return 0;
}
