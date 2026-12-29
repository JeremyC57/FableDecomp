// Links the row's object: std::iter_swap over pair<pair<long, long>, CEngineTextureDecal>. The two values change places, blends of any number with them; nothing is lost
// or freed twice, and an element swapped with itself stays. The copy constructor of the blend vector 0x005BB346 is bound here.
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
static int g_descs = 0;
extern "C" Desc* __fastcall DescCopy(Desc* self, int, const Desc* other) { ++g_descs; *self = *other; return self; }   // 0x005BAA49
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
static bool Has(const Elem& e, unsigned long seed, int blends)       // the same values, room behind them allowed
{
    int i; if (e.Key != (long)seed + 7 || e.Key2 != (long)seed + 8 || e.Texture != (long)seed || e.Id != (long)seed + 1 || e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end < e.Blends.last) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
extern "C" void __fastcall Row(Elem* a, Elem* b);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@8=??$iter_swap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
#pragma comment(linker, "/alternatename:??0?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAE@ABV01@@Z=@VecCopy@12")
static int g_vectors = 0;
extern "C" Vec* __fastcall VecCopy(Vec* self, int, const Vec* other)
{
    size_t bytes = other->last - other->first; ++g_vectors; self->first = bytes ? (char*)malloc(bytes) : 0;
    std::memcpy(self->first, other->first, bytes); self->last = self->end = self->first + bytes; return self;
}
int main()
{
    static const int counts[4] = { 0, 1, 2, 4 }; int i, j;
    for (i = 0; i < 4; ++i) for (j = 0; j < 4; ++j) {
        Elem a, b; int live; Make(a, 10, counts[i]); Make(b, 20, counts[j]); g_vectors = 0; live = Live();
        Row(&a, &b);
        CHECK(Has(a, 20, counts[j]) && Has(b, 10, counts[i])); CHECK(a.Blends.first != b.Blends.first || a.Blends.first == 0);
        CHECK(g_vectors == 1 && g_wrong == 0 && Live() == live + (i == 0 && j > 0) + (j == 0 && i > 0));
        Row(&a, &a);
        CHECK(Has(a, 20, counts[j]) && g_wrong == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bee280_TEST PASS\n");
    return 0;
}
