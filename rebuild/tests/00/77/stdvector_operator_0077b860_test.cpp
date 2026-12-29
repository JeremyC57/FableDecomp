// Links the row's object: std::vector<CEngineTextureDecal>::operator=. The three ways of STLport: more elements than the block holds (new block, _M_clear), no more
// than there are now (assign, destroy the rest), room for the rest (assign, copy the rest behind). The range
// destruction 0x00709940 and _M_clear 0x0070B1C0 are bound here.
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
static bool Has(const Elem& e, unsigned long seed, int blends)       // the same values, room behind them allowed
{
    int i; if (e.Texture != (long)seed || e.Id != (long)seed + 1 || e.Blends.last != e.Blends.first + blends * 16 || e.Blends.end < e.Blends.last) return false;
    for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != seed * 100 + i) return false;
    return true;
}
extern "C" Vec* __fastcall Row(Vec* self, int, const Vec* other);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@12=??4?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEAAV01@ABV01@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXXZ=@Clear@8")
static int g_destroys = 0, g_clears = 0; static const void *g_first, *g_last;
class CEngineTextureDecal;
namespace std { template <class I> void __fastcall _Destroy(I first, I last); }
template <> void __fastcall std::_Destroy(CEngineTextureDecal* first, CEngineTextureDecal* last) { ++g_destroys; g_first = first; g_last = last; }
extern "C" void __fastcall Clear(Vec* self, int) { ++g_clears; g_first = self->first; g_last = self->last; }
int main()
{
    static const int from[4] = { 2, 0, 1, 3 }, to[4] = { 1, 2, 0, 4 }; Elem source[4]; Vec x; int size, room, n, i;
    for (i = 0; i < 4; ++i) Make(source[i], 10 * (i + 1), from[i]);
    for (n = 0; n <= 4; ++n) for (size = 0; size <= 4; ++size) for (room = size; room <= 5; ++room) {
        Vec v; Elem* old = room ? (Elem*)malloc(room * sizeof(Elem)) : 0; Elem* e; int live;
        for (i = 0; i < size; ++i) Make(old[i], 500 + 10 * i, to[i]);
        v.first = (char*)old; v.last = (char*)(old + size); v.end = (char*)(old + room);
        x.first = (char*)source; x.last = (char*)(source + n); x.end = x.last;
        g_destroys = g_clears = 0; g_first = g_last = 0; live = Live();
        CHECK(Row(&v, 0, &x) == &v);
        e = (Elem*)v.first; CHECK(v.last == (char*)(e + n) && g_wrong == 0);
        for (i = 0; i < n; ++i) { CHECK(Has(e[i], 10 * (i + 1), from[i])); CHECK(from[i] == 0 || e[i].Blends.first != source[i].Blends.first); }
        if (n > room) { CHECK(e != old && IsBlock(e, n * sizeof(Elem)) && v.end == v.last); CHECK(g_clears == 1 && g_first == old && g_last == old + size && g_destroys == 0); for (i = 0; i < n; ++i) CHECK(Is(e[i], 10 * (i + 1), from[i])); }
        else if (size >= n) { CHECK(e == old && v.end == (char*)(old + room)); CHECK(g_clears == 0 && g_destroys == 1 && g_first == old + n && g_last == old + size); }
        else { CHECK(e == old && v.end == (char*)(old + room)); CHECK(g_clears == 0 && g_destroys == 0); for (i = size; i < n; ++i) CHECK(Is(e[i], 10 * (i + 1), from[i])); }
        { int was = g_count, descs = g_descs; Row(&v, 0, &v); CHECK(v.first == (char*)e && v.last == (char*)(e + n) && g_count == was && g_descs == descs); }          // itself: nothing
    }
    for (i = 0; i < 4; ++i) CHECK(Is(source[i], 10 * (i + 1), from[i]));
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0077b860_TEST PASS\n");
    return 0;
}
