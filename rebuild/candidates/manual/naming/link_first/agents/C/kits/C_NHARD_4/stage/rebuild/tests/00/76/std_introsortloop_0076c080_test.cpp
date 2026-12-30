// Behaviour test for 0x0076C080 std::__introsort_loop, linked with the row's object: ranges of more than 16 are cut at the median of the first, the middle and the last element; the right part first; at depth 0 the range goes to __partial_sort.
#include <stdio.h>
#include <string.h>

static int g_line;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d)\n", __LINE__, #c, g_line); return 1; } } while (0)
static int g_destroyed;                                                 // destructor calls of the descriptor's base
class CBaseClass { public: virtual ~CBaseClass(); };
CBaseClass::~CBaseClass() { ++g_destroyed; }
namespace NParticleEngine {
template <class K, class V> class CParticleUpdateParamCallback;
template <class K, class V> class CParticleUpdateParamDesc : public CBaseClass { public: CParticleUpdateParamCallback<K, V>* Callback; V Index; };
}
namespace std {
template <class A, class B> struct pair { A first; B second; };
struct random_access_iterator_tag { };
struct __false_type { };
}
typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > E;
namespace NParticleEngine {
template <class K, class V> class CParticleUpdateParameters {
public:
    template <class T> class CParticleUpdateCCompareParamDesc { public: bool operator()(const E& a, const E& b) const { return a.first < b.first; } };
};
}
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long> C;
typedef NParticleEngine::CParticleUpdateParamCallback<unsigned long, unsigned long>* TCallback;
typedef unsigned long TKey;
static void Put(E& e, TKey key, unsigned long tag) { e.first = key; e.second.Callback = (TCallback)(tag * 16 + 8); e.second.Index = tag; }
static unsigned long Tag(const E& e) { return e.second.Callback == (TCallback)(e.second.Index * 16 + 8) ? e.second.Index : 0xffffffffUL; }
static bool Balanced() { return true; }
static TKey NextKey(unsigned long r) { return (r >> 9) % 50 + ((r >> 5) & 1 ? 0x80000000UL : 0); }   // half of the keys are above 0x7fffffff

enum { MAX = 70 };
static E g_room[MAX + 2], g_model[MAX + 2];                             // one element more on each side
static E* const g_a = g_room + 1;
static E* const g_m = g_model + 1;
static unsigned long g_seed = 12345;
static unsigned long Random() { g_seed = g_seed * 1103515245UL + 12345UL; return g_seed; }
static void Fill(int n)                                                 // the same n elements in both arrays, all others a mark
{
    for (int i = 0; i < MAX + 2; ++i) { Put(g_room[i], (TKey)7777, 900 + i); Put(g_model[i], (TKey)7777, 900 + i); }
    for (int k = 0; k < n; ++k) { TKey key = NextKey(Random()); Put(g_a[k], key, k + 1); Put(g_m[k], key, k + 1); }
}
static bool Same() { for (int i = 0; i < MAX + 2; ++i) if (g_room[i].first != g_model[i].first || Tag(g_room[i]) != Tag(g_model[i]) || Tag(g_room[i]) == 0xffffffffUL) return false; return true; }
static bool Sorted(int from, int to) { for (int i = from + 1; i < to; ++i) if (g_a[i].first < g_a[i - 1].first) return false; return true; }
struct SCall { int What, First, Last, N; unsigned long Tag; };          // a call of the row, in its order
static SCall g_call[400]; static int g_calls;
static void Log(int what, const E* first, const E* last, int n, unsigned long tag) { SCall& c = g_call[g_calls++ % 400]; c.What = what; c.First = (int)(first - g_a); c.Last = (int)(last - g_a); c.N = n; c.Tag = tag; }
static bool Call(int i, int what, int first, int last, int n, unsigned long tag) { const SCall& c = g_call[i]; return i < g_calls && c.What == what && c.First == first && c.Last == last && c.N == n && c.Tag == tag; }
static bool Less(const E& a, const E& b) { return a.first < b.first; }
static void Insert(E* first, E* last) { E v = *last; while (last != first && Less(v, last[-1])) { *last = last[-1]; --last; } *last = v; }      // last into the sorted range before it
static void SortAll(E* first, E* last) { for (E* i = first; i != last; ++i) Insert(first, i); }
namespace std {
template <class I, class T, class N, class P> void __fastcall __introsort_loop(I first, I last, T*, N depth, P comp);
template <class I, class T, class P> I __fastcall __unguarded_partition(I first, I last, T pivot, P comp);
template <class I, class T, class P> void __fastcall __partial_sort(I first, I middle, I last, T*, P comp);
static E* Partition(E* first, E* last, E pivot)
{
    for (;;) { while (Less(*first, pivot)) ++first; --last; while (Less(pivot, *last)) --last; if (!(first < last)) return first; E t = *first; *first = *last; *last = t; ++first; }
}
template <> E* __fastcall __unguarded_partition<E*, E, C>(E* first, E* last, E pivot, C) { Log(5, first, last, 0, Tag(pivot)); return Partition(first, last, pivot); }
template <> void __fastcall __partial_sort<E*, E, C>(E* first, E* middle, E* last, E*, C) { Log(6, first, last, (int)(middle - g_a), 0); SortAll(first, last); }
struct SModel { int What, First, Last; unsigned long Tag; };
static SModel g_want[400]; static int g_wants;
static const E& Median(const E& a, const E& b, const E& c) { if (Less(a, b)) return Less(b, c) ? b : Less(a, c) ? c : a; return Less(a, c) ? a : Less(b, c) ? c : b; }
static void Loop(E* first, E* last, int depth)
{
    while (last - first > 16) {
        SModel& w = g_want[g_wants++]; w.First = (int)(first - g_m); w.Last = (int)(last - g_m);
        if (depth == 0) { w.What = 6; w.Tag = 0; SortAll(first, last); return; }
        --depth; E pivot = Median(*first, first[(last - first) / 2], last[-1]); w.What = 5; w.Tag = Tag(pivot);
        E* cut = Partition(first, last, pivot); Loop(cut, last, depth); last = cut;
    }
}
}

int main()
{
    for (g_line = 0; g_line <= 3 * MAX; ++g_line) {
        int n = g_line % (MAX + 1), depth = g_line / MAX * 2; Fill(n); g_calls = std::g_wants = 0;
        std::__introsort_loop(g_a, g_a + n, (E*)0, depth, C());
        std::Loop(g_m, g_m + n, depth);
        CHECK(g_calls == std::g_wants && Same());
        for (int i = 0; i < g_calls; ++i) { const std::SModel& m = std::g_want[i]; CHECK(Call(i, m.What, m.First, m.Last, m.What == 6 ? m.Last : 0, m.Tag)); }
    }
    CHECK(g_line == 3 * MAX + 1);
    puts("0076c080_TEST PASS");
    return 0;
}
