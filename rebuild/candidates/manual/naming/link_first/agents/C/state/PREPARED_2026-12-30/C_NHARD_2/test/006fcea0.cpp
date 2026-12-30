// Links the row's object: std::__partial_sort for the pairs of a key and its animation events. Expected: the smallest pairs of the range stand in rising order of the keys in front of the middle; a pair behind it goes into the heap only when its key is less than the one on top.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees; static bool g_full;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    if (g_full) return 0; int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; std::memset(p, 0xCD, 256 * need); return p;
    }
    std::exit(3); return 0;
}
static int Find(const void* p) { int at = (int)((const char*)p - g_arena); return at >= 0 && at < 4096 * 256 && at % 256 == 0 && g_slots[at / 256] > 0 ? at / 256 : -1; }
static bool Live(const void* p) { return Find(p) >= 0; }
static size_t Size(const void* p) { int i = Find(p); return i < 0 ? 0 : g_sizes[i]; }
extern "C" void __cdecl free(void* p)
{
    if (!p) return; int i = Find(p), k; CHECK(i >= 0); if (i < 0) return; std::memcpy(g_last, p, 256); int slots = g_slots[i]; for (k = 0; k < slots; ++k) g_slots[i + k] = 0; ++g_frees; std::memset(p, 0xDD, 256 * slots);
}
void* __cdecl operator new(size_t size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
void* __cdecl operator new[](size_t size) { return malloc(size); }
void __cdecl operator delete[](void* p) { free(p); }
static int LiveBlocks() { int n = 0; for (int i = 0; i < 4096; ++i) n += g_slots[i] > 0; return n; }
static void Reset() { g_mallocs = g_frees = 0; }
namespace NAnimationEvents { class CEvent { public: unsigned long Index; float Time; }; }
template <class T, long N> class CSmallVector {
public:
    T* Start; long Size;
    CSmallVector() : Start(0), Size(0) { } CSmallVector(const CSmallVector& o) : Start(0), Size(0) { Take(o); }
    CSmallVector& operator=(const CSmallVector& o) { if (&o != this) Take(o); return *this; } ~CSmallVector() { delete[] Start; Start = 0; Size = 0; }
    void Take(const CSmallVector& o) { delete[] Start; Start = new T[o.Size]; Size = o.Size; for (long i = 0; i < Size; ++i) Start[i] = o.Start[i]; }
};
template <class K, class T> class CKeyPairCompareLess { };
namespace std { template <class A, class B> struct pair { A first; B second; }; }
typedef CSmallVector<NAnimationEvents::CEvent, 32> Events; typedef std::pair<unsigned long, Events> Keyed; typedef CKeyPairCompareLess<unsigned long, Events> Less;
struct Plain { unsigned long Key; int Tag; };                        // what a pair stands for: the key, and the tag that its events are made from
static void Set(Keyed& k, const Plain& p) { k.first = p.Key; delete[] k.second.Start; k.second.Size = p.Tag % 4; k.second.Start = new NAnimationEvents::CEvent[p.Tag % 4]; for (int i = 0; i < p.Tag % 4; ++i) { k.second.Start[i].Index = 100 * p.Tag + i; k.second.Start[i].Time = p.Tag + 0.25f * i; } }
static bool Is(const Keyed& k, const Plain& p) { if (k.first != p.Key || k.second.Size != p.Tag % 4 || !Live(k.second.Start)) return false; for (int i = 0; i < p.Tag % 4; ++i) if (k.second.Start[i].Index != 100u * p.Tag + i || k.second.Start[i].Time != p.Tag + 0.25f * i) return false; return true; }
static void PushModel(Plain* a, int hole, int top, Plain v) { int up = (hole - 1) / 2; while (hole > top && a[up].Key < v.Key) { a[hole] = a[up]; hole = up; up = (hole - 1) / 2; } a[hole] = v; }
static void AdjustModel(Plain* a, int hole, int size, Plain v)
{
    int top = hole, child = 2 * hole + 2; while (child < size) { if (a[child].Key < a[child - 1].Key) --child; a[hole] = a[child]; hole = child; child = 2 * child + 2; }
    if (child == size) { a[hole] = a[child - 1]; hole = child - 1; } PushModel(a, hole, top, v);
}
static int g_next = 7; static int Next(int limit) { g_next = g_next * 1103 + 12345 & 0x7FFFFFF; return (g_next >> 7) % limit; }
static int g_adjusted;
namespace std {                                                      // the callee is a template: its name is spelled by the compiler. It does the same with the pairs as AdjustModel with plain ones
template <class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D size, T value, C)
{
    ++g_adjusted; D top = hole, child = 2 * hole + 2; while (child < size) { if (first[child].first < first[child - 1].first) --child; first[hole] = first[child]; hole = child; child = 2 * child + 2; }
    if (child == size) { first[hole] = first[child - 1]; hole = child - 1; } for (D up = (hole - 1) / 2; hole > top && first[up].first < value.first; up = (hole - 1) / 2) { first[hole] = first[up]; hole = up; } first[hole] = value;
}
template void __fastcall __adjust_heap(Keyed*, int, int, Keyed, Less);
}
static int g_made, g_popped, g_sorted; static Keyed *g_first, *g_middle;
namespace std {                                                      // the three callees: the same steps with the pairs as PartialModel takes with plain ones
template <class I, class C, class T, class D> void __fastcall __make_heap(I first, I last, C less, T* type, D* distance)
{
    ++g_made; CHECK(first == g_first && last == g_middle && type == 0 && distance == 0); for (D n = (D)(last - first), i = n / 2 - 1; i >= 0; --i) __adjust_heap(first, i, n, T(first[i]), less);
}
template <class I, class T, class C, class D> void __fastcall __pop_heap(I first, I last, I result, T value, C less, D* distance)
{
    ++g_popped; CHECK(first == g_first && last == g_middle && distance == 0 && g_made == 1 && g_sorted == 0); CHECK(Live(value.second.Start) && value.second.Start != result->second.Start && value.first == result->first);
    *result = *first; __adjust_heap(first, (D)0, (D)(last - first), value, less);
}
template <class I, class C> void __fastcall sort_heap(I first, I last, C less)
{
    ++g_sorted; CHECK(first == g_first && last == g_middle && g_made == 1); for (int n = (int)(last - first) - 1; n > 0; --n) { Keyed value(first[n]); first[n] = first[0]; __adjust_heap(first, 0, n, value, less); }
}
template void __fastcall __make_heap(Keyed*, Keyed*, Less, Keyed*, int*);
template void __fastcall __pop_heap(Keyed*, Keyed*, Keyed*, Keyed, Less, int*);
template void __fastcall sort_heap(Keyed*, Keyed*, Less);
}
extern "C" void __fastcall Row(Keyed* first, Keyed* middle, Keyed* last, Keyed* type, Less less);
#pragma comment(linker, "/alternatename:@Row@20=??$__partial_sort@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@U12@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@000V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z")
static int g_start; static Keyed g_pairs[16]; static Plain g_plain[16];
static void Start(int n, int keys) { for (int i = 0; i < 16; ++i) { g_plain[i].Key = i < n ? Next(keys) * 0x10000001u : i & 1 ? 0u : 0x80000000u + i; g_plain[i].Tag = 1 + Next(90); Set(g_pairs[i], g_plain[i]); } }
static void Compare() { for (int i = 0; i < 16; ++i) CHECK(Is(g_pairs[i], g_plain[i])); CHECK(LiveBlocks() == g_start + 16); Reset(); }
static int PartialModel(Plain* a, int middle, int last)              // gives back how many pairs went into the heap
{
    int i, popped = 0; Plain v; for (i = middle / 2 - 1; i >= 0; --i) AdjustModel(a, i, middle, a[i]);
    for (i = middle; i < last; ++i) if (a[i].Key < a[0].Key) { v = a[i]; a[i] = a[0]; AdjustModel(a, 0, middle, v); ++popped; }
    for (i = middle - 1; i > 0; --i) { v = a[i]; a[i] = a[0]; AdjustModel(a, 0, i, v); } return popped;
}
int main()
{
    int n, m, i, round, popped, all = 0; Less less; g_start = LiveBlocks();
    for (round = 0; round < 12; ++round) for (n = 0; n < 16; ++n) for (m = 0; m <= n; ++m) {
        Start(n, 9); g_made = g_popped = g_sorted = 0; g_first = g_pairs; g_middle = g_pairs + m; Row(g_pairs, g_pairs + m, g_pairs + n, 0, less);
        popped = PartialModel(g_plain, m, n); all += popped; CHECK(g_made == 1 && g_sorted == 1 && g_popped == popped); Compare();
        for (i = 1; i < m; ++i) CHECK(g_pairs[i - 1].first <= g_pairs[i].first); for (i = m; m && i < n; ++i) CHECK(g_pairs[m - 1].first <= g_pairs[i].first);
    }
    CHECK(all > 1000);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006fcea0_TEST PASS\n");
    return 0;
}
