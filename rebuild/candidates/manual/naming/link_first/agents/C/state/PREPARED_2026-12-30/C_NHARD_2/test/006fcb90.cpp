// Links the row's object: std::sort_heap for the pairs of a key and its animation events. Expected: a heap comes out in rising order of the keys; ranges of 0 and 1 pair stay as they are.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
// The test's own heap: slots of 256 bytes, taken in turn, so that a block given back is not used again soon; it is filled, and it must not come back twice.
static char g_arena[4096 * 256], g_last[256]; static int g_slots[4096], g_sizes[4096]; static int g_turn, g_mallocs, g_frees;       // g_last: what the block held that was given back last
extern "C" void* __cdecl malloc(size_t size)
{
    int need = (int)((size + 255) / 256) + (size == 0), tried, k; ++g_mallocs;
    for (tried = 0; tried < 4096; ++tried, g_turn = (g_turn + 1) % 4096) {
        if (g_turn + need > 4096) continue; for (k = 0; k < need && !g_slots[g_turn + k]; ++k) ; if (k < need) continue;
        for (k = 0; k < need; ++k) g_slots[g_turn + k] = -1; char* p = g_arena + 256 * g_turn; g_slots[g_turn] = need; g_sizes[g_turn] = (int)size; g_turn = (g_turn + need) % 4096; for (size_t i = 0; i < size; ++i) p[i] = (char)0xCD; return p;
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
extern "C" void __fastcall Row(Keyed* first, Keyed* last, Less less);
#pragma comment(linker, "/alternatename:@Row@12=??$sort_heap@PAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@std@@YIXPAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@Z")
static int g_start; static Keyed g_pairs[16]; static Plain g_plain[16];
static void Start(int n, int keys) { for (int i = 0; i < 16; ++i) { g_plain[i].Key = i < n ? Next(keys) * 0x10000001u : 0x80000000u + i; g_plain[i].Tag = 1 + Next(90); Set(g_pairs[i], g_plain[i]); } }
static void Compare(int extra) { for (int i = 0; i < 16; ++i) CHECK(Is(g_pairs[i], g_plain[i])); CHECK(LiveBlocks() == g_start + 16 + extra); Reset(); }
int main()
{
    int n, i, round; Keyed value; Less less; Plain v; g_start = LiveBlocks();
    for (round = 0; round < 60; ++round) for (n = 0; n < 16; ++n) {
        Start(n, 9); for (i = n / 2 - 1; i >= 0; --i) AdjustModel(g_plain, i, n, g_plain[i]); for (i = 0; i < n; ++i) Set(g_pairs[i], g_plain[i]);
        g_adjusted = 0; Row(g_pairs, g_pairs + n, less); CHECK(g_adjusted == (n > 1 ? n - 1 : 0));
        for (i = n - 1; i > 0; --i) { v = g_plain[i]; g_plain[i] = g_plain[0]; AdjustModel(g_plain, 0, i, v); } Compare(0);
        for (i = 1; i < n; ++i) CHECK(g_pairs[i - 1].first <= g_pairs[i].first);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("006fcb90_TEST PASS\n");
    return 0;
}
