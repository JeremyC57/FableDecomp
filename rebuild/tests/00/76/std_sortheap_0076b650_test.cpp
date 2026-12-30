// Behaviour test for 0x0076B650 std::sort_heap, linked with the row's object: a heap is taken apart from its end: the last value is kept, the top goes to the end, __adjust_heap from the top with the kept value.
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
template <class I, class N, class T, class P> void __fastcall __adjust_heap(I first, N hole, N len, T val, P comp);
template <class I, class P> void __fastcall sort_heap(I first, I last, P comp);
static void Adjust(E* first, int hole, int len, E val)                  // STLport's __adjust_heap with __push_heap
{
    int top = hole, child = 2 * hole + 2;
    while (child < len) { if (Less(first[child], first[child - 1])) --child; first[hole] = first[child]; hole = child; child = 2 * (child + 1); }
    if (child == len) { first[hole] = first[child - 1]; hole = child - 1; }
    int parent = (hole - 1) / 2;
    while (hole > top && Less(first[parent], val)) { first[hole] = first[parent]; hole = parent; parent = (hole - 1) / 2; }
    first[hole] = val;
}
template <> void __fastcall __adjust_heap<E*, int, E, C>(E* first, int hole, int len, E val, C) { Log(3, first, first + hole, len, Tag(val)); Adjust(first, hole, len, val); }
static void MakeHeap(E* first, int n) { for (int p = (n - 2) / 2; n > 1 && p >= 0; --p) { E v = first[p]; Adjust(first, p, n, v); } }
static void PopHeap(E* first, int n) { E v = first[n - 1]; first[n - 1] = first[0]; Adjust(first, 0, n - 1, v); }
}

int main()
{
    for (g_line = 0; g_line < 40; ++g_line) {
        int n = g_line; Fill(n); std::MakeHeap(g_a, n); std::MakeHeap(g_m, n); g_calls = 0; int calls = 0;
        unsigned long tag[MAX]; E keep[MAX]; for (int k = 0; k < n; ++k) keep[k] = g_m[k];
        for (int len = n; len > 1; --len) { tag[calls++] = Tag(g_m[len - 1]); std::PopHeap(g_m, len); }
        std::sort_heap(g_a, g_a + n, C());
        CHECK(g_calls == calls);
        for (int i = 0; i < calls; ++i) CHECK(Call(i, 3, 0, 0, n - 1 - i, tag[i]));
        CHECK(Same() && Sorted(0, n));
    }
    puts("0076b650_TEST PASS");
    return 0;
}
