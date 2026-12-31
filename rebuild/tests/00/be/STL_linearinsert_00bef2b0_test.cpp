// Links the row's object: std::__linear_insert(first, last, value, less) over pair<pair<long, long>, CEngineTextureDecal>. A value below the first element moves [first, last) one place up and becomes the first; any other one goes to
// __unguarded_linear_insert as a copy. The value itself is destroyed. __unguarded_linear_insert and the element constructor of the blends are bound here; __copy_backward is in the row's object.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Vec { char *first, *last, *end; };
struct Elem { long Key, Key2; long Texture, Id; Vec Blends; };
extern "C" unsigned long* __fastcall DescCopy(unsigned long* self, int, const unsigned long* other) { std::memcpy(self, other, 16); return self; }     // a CCompositeBlendDesc
static Elem Make(long key, long key2, int id, int blends)
{
    Elem e; int i; e.Key = key; e.Key2 = key2; e.Texture = id * 100; e.Id = id; e.Blends.first = blends ? (char*)malloc(blends * 16) : 0; e.Blends.last = e.Blends.end = e.Blends.first + blends * 16;
    for (i = 0; i < blends * 4; ++i) ((unsigned long*)e.Blends.first)[i] = id * 100 + i; return e;
}
static bool Whole(const Elem& e, int blends) { int i; if (e.Texture != e.Id * 100 || e.Blends.last - e.Blends.first != blends * 16) return false; for (i = 0; i < blends * 4; ++i) if (((unsigned long*)e.Blends.first)[i] != (unsigned long)e.Id * 100 + i) return false; return blends == 0 || SizeOf(e.Blends.first) != 0; }
static bool Less(const Elem& a, const Elem& b) { return a.Key < b.Key || (a.Key == b.Key && a.Key2 < b.Key2); }
static Elem g_row[6]; static int g_n = 0, g_plain = 0, g_id = 0, g_blends = 0;
extern "C" void __fastcall InsertPlain(Elem* last, int, Elem value, int less) { ++g_plain; CHECK(last == g_row + g_n && less == 0x1234 && value.Id == g_id && Whole(value, g_blends)); free(value.Blends.first); }
extern "C" void __fastcall Row(Elem* first, Elem* last, Elem value, int less);
#pragma comment(linker, "/alternatename:@Row@40=??$__linear_insert@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0U10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
#pragma comment(linker, "/alternatename:?__unguarded_linear_insert@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@1@U21@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z=@InsertPlain@40")
int main()
{
    int a, b, blends, i;                                                               // the value's keys against the first element's (5, 5)
    for (g_n = 1; g_n < 5; ++g_n) for (a = 4; a < 7; ++a) for (b = 4; b < 7; ++b) for (blends = 0; blends < 4; ++blends) {
        NewHeap(); for (i = 0; i < g_n; ++i) g_row[i] = Make(5 + i, 5, i + 1, 1); std::memset(&g_row[g_n], 0, sizeof(Elem)); g_id = 9; g_blends = blends; g_plain = 0; Elem value = Make(a, b, 9, blends); int live = Live(); bool low = a < 5 || (a == 5 && b < 5);
        Row(g_row, g_row + g_n, value, 0x1234); CHECK(g_plain == !low && g_wrong == 0 && (blends == 0 || SizeOf(value.Blends.first) == 0));
        if (low) { CHECK(g_row[0].Key == a && g_row[0].Key2 == b && g_row[0].Id == 9 && Whole(g_row[0], blends)); for (i = 0; i < g_n; ++i) CHECK(g_row[i + 1].Id == i + 1 && Whole(g_row[i + 1], 1)); CHECK(Live() == g_n + 1); }   // each element owns one block; the first keeps its own when the value has no blends
        else CHECK(Live() == live - (blends != 0));
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00bef2b0_TEST PASS\n");
    return 0;
}
