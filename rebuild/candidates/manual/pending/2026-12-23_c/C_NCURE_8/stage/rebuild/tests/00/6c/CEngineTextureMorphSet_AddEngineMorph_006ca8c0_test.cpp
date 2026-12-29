// Links the row's object: CEngineTextureMorphSet::AddEngineMorph. A morph with the given texture, id 0 and no blends goes behind the last one; its address is returned.
// The block grows to twice its size when it is full.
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
struct Elem { long Texture, Id; Vec Blends; };
static int g_descs = 0;
extern "C" Desc* __fastcall DescCopy(Desc* self, int, const Desc* other) { ++g_descs; *self = *other; return self; }   // 0x005BAA49
static void Make(Elem& e, unsigned long seed, int blends)
{
    int i; e.Texture = seed; e.Id = seed + 1; e.Blends.first = e.Blends.last = e.Blends.end = 0;
    if (blends) { e.Blends.first = (char*)malloc(blends * 16); e.Blends.last = e.Blends.end = e.Blends.first + blends * 16; }
    for (i = 0; i < blends * 4; ++i) ((unsigned long*)e.Blends.first)[i] = seed * 100 + i;
}
static bool Is(const Elem& e, unsigned long seed, int blends)        // the values of Make in a block of their own size
{
    int i; if (e.Texture != (long)seed || e.Id != (long)seed + 1) return false;
    if (e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end != e.Blends.last) return false;
    if (blends ? !IsBlock(e.Blends.first, blends * 16) : e.Blends.first != 0) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
extern "C" Elem* __fastcall Row(Vec* self, int, long texture);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=?AddEngineMorph@CEngineTextureMorphSet@@IAEPAVCEngineTextureMorph@@J@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
int main()
{
    int i, before; Vec v = { 0, 0, 0 }; Elem* e; const int rooms[5] = { 1, 2, 4, 4, 8 };
    before = Live();
    for (i = 0; i < 5; ++i) {
        int j; Elem* made = Row(&v, 0, 70 + i); e = (Elem*)v.first;
        CHECK(IsBlock(e, rooms[i] * sizeof(Elem))); CHECK(v.last == (char*)(e + i + 1) && v.end == (char*)(e + rooms[i])); CHECK(made == e + i);
        CHECK(made->Texture == 70 + i && made->Id == 0 && made->Blends.first == 0 && made->Blends.last == 0 && made->Blends.end == 0);
        Make(e[i], 10 * (i + 1), 2);                                 // as a caller that adds blends
        for (j = 0; j <= i; ++j) CHECK(Is(e[j], 10 * (j + 1), 2));
        CHECK(Live() == before + 2 + i); CHECK(g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006ca8c0_TEST PASS\n");
    return 0;
}
