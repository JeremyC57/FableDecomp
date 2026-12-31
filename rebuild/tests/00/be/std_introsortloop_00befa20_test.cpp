// Links the row's object: std::__introsort_loop(first, last, 0, depth, less) over pair<pair<long, long>, CEngineTextureDecal>. Up to 16 elements nothing is done; else the range is split at the median of its first, middle and last
// element, the upper part goes on in a call of its own and the lower part in the loop; with no depth left the range goes to __partial_sort whole. The split, __partial_sort and the element constructor of the blends are bound here.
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
enum { MANY = 200 }; static Elem g_row[MANY], g_was[MANY]; static int g_n = 0, g_splits = 0, g_sorts = 0, g_depth = 0;
static long g_low[256], g_high[256]; static int g_level[256];                          // the ranges to split, with the depth they were reached at
static int Pick(const Elem* first, const Elem* last) { const Elem &a = *first, &b = first[(last - first) / 2], &c = last[-1]; const Elem* m = Less(a, b) ? (Less(b, c) ? &b : Less(a, c) ? &c : &a) : Less(a, c) ? &a : Less(b, c) ? &c : &b; return m->Id; }
extern "C" Elem* __fastcall Split(Elem* first, Elem* last, Elem pivot, int less)
{
    CHECK(less == 0x1234 && last - first > 16 && g_splits < 255 && pivot.Id == Pick(first, last) && Whole(pivot, pivot.Id % 3)); g_low[g_splits] = first - g_row; g_high[g_splits++] = last - g_row; free(pivot.Blends.first);
    for (;;) { while (Less(*first, pivot)) ++first; --last; while (Less(pivot, *last)) --last; if (!(first < last)) return first; Elem t = *first; *first = *last; *last = t; ++first; }
}
extern "C" void __fastcall SortAll(Elem* first, Elem* middle, Elem* last, Elem* none, int less)
{
    ++g_sorts; CHECK(less == 0x1234 && middle == last && none == 0 && last - first > 16); Elem *i, *j; for (i = first; i != last; ++i) for (j = i; j != first && Less(*j, j[-1]); --j) { Elem t = *j; *j = j[-1]; j[-1] = t; }
}
extern "C" void __fastcall Row(Elem* first, Elem* last, Elem* none, int depth, int less);
#pragma comment(linker, "/alternatename:@Row@20=??$__introsort_loop@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@HV?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@00HV?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z")
#pragma comment(linker, "/alternatename:??0CCompositeBlendDesc@@QAE@ABV0@@Z=@DescCopy@12")
#pragma comment(linker, "/alternatename:?__unguarded_partition@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@1@PAU21@0U21@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z=@Split@40")
#pragma comment(linker, "/alternatename:?__partial_sort@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@1@000V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z=@SortAll@20")
int main()
{
    static const int counts[10] = { 0, 1, 2, 16, 17, 18, 33, 64, 121, 200 }; int c, kind, i, j;
    for (c = 0; c < 10; ++c) for (kind = 0; kind < 8; ++kind) for (g_depth = 0; g_depth < 13; g_depth += 1 + 3 * (g_depth > 1)) {
        NewHeap(); g_n = counts[c]; unsigned long r = 12345 + kind; int seen[MANY + 1];
        for (i = 0; i < g_n; ++i) { r = r * 1103515245 + 12345; long k = kind == 0 ? i : kind == 1 ? g_n - i : kind == 2 ? 0 : kind < 5 ? (long)(r >> 16) % 5 - 2 : (long)(r >> 8) % 1000 - 500; g_row[i] = Make(k, (long)(r >> 20) % (kind == 2 ? 1000 : 3) - 1, i + 1, (i + 1) % 3); }
        g_splits = g_sorts = 0; int live = Live(); Row(g_row, g_row + g_n, 0, g_depth, 0x1234); CHECK(Live() == live && g_wrong == 0);
        std::memset(seen, 0, sizeof(seen)); for (i = 0; i < g_n; ++i) { CHECK(g_row[i].Id >= 1 && g_row[i].Id <= g_n && ++seen[g_row[i].Id] == 1 && Whole(g_row[i], g_row[i].Id % 3)); }
        for (i = 0; i < g_n; ++i) for (j = i + 17; j < g_n; ++j) CHECK(!Less(g_row[j], g_row[i]));                                    // runs of at most 16 are left
        if (g_n <= 16) CHECK(g_splits == 0 && g_sorts == 0); else if (g_depth == 0) CHECK(g_splits == 0 && g_sorts == 1); else CHECK(g_splits >= 1 && g_low[0] == 0 && g_high[0] == g_n);
        for (i = 1; i < g_splits; ++i) CHECK(g_low[i] >= 0 && g_high[i] <= g_n); if (g_depth == 1) CHECK(g_splits <= 1 && g_sorts <= 2);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00befa20_TEST PASS\n");
    return 0;
}
