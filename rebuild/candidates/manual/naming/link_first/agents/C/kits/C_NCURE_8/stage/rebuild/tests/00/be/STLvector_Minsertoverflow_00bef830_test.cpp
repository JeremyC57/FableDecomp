// Links the row's object: std::vector<pair<pair<long, long>, CEngineTextureDecal>>::_M_insert_overflow. A new block for size + max(size, n) elements takes the elements before the
// position, n copies of the value and, unless atEnd, the elements behind it; the old elements, their blends and the old block are freed.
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
extern "C" void __fastcall Row(Vec* self, int, Elem* position, const Elem* value, const void* tag, unsigned int n, bool atEnd);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@IAEXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@ABU32@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
int main()
{
    static const int blends[4] = { 2, 0, 1, 3 };
    static const struct { int size, spare, at, n; bool atEnd; } cases[] = { { 3, 0, 1, 1, false }, { 3, 1, 2, 5, false }, { 4, 0, 4, 1, true }, { 4, 0, 0, 1, false }, { 0, 0, 0, 1, true }, { 3, 6, 1, 2, true } };
    int c, i; char tag = 0; Elem value; Make(value, 900, 2);
    for (c = 0; c < 6; ++c) {
        int size = cases[c].size, at = cases[c].at, n = cases[c].n, room = size + (size > n ? size : n), behind = cases[c].atEnd ? 0 : size - at, before = Live(), kept = 0;
        Vec v = { 0, 0, 0 }; Elem* e = 0;
        if (size) { e = (Elem*)malloc((size + cases[c].spare) * sizeof(Elem)); v.first = (char*)e; v.last = (char*)(e + size); v.end = (char*)(e + size + cases[c].spare); }
        for (i = 0; i < size; ++i) Make(e[i], 10 * (i + 1), blends[i]);
        Row(&v, 0, e + at, &value, &tag, n, cases[c].atEnd);
        e = (Elem*)v.first;
        CHECK(IsBlock(e, room * sizeof(Elem))); CHECK(v.last == (char*)(e + at + n + behind) && v.end == (char*)(e + room));
        for (i = 0; i < at; ++i) { CHECK(Is(e[i], 10 * (i + 1), blends[i])); kept += blends[i] != 0; }
        for (i = 0; i < n; ++i) { CHECK(Is(e[at + i], 900, 2)); CHECK(e[at + i].Blends.first != value.Blends.first); }
        for (i = 0; i < behind; ++i) { CHECK(Is(e[at + n + i], 10 * (at + i + 1), blends[at + i])); kept += blends[at + i] != 0; }
        CHECK(Live() == before + 1 + n + kept); CHECK(g_wrong == 0); CHECK(Is(value, 900, 2));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bef830_TEST PASS\n");
    return 0;
}
