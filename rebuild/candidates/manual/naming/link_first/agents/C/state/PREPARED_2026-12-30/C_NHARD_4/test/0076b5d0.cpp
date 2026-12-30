// Behaviour test for 0x0076B5D0 std::__linear_insert, linked with the row's object: a value below the first element moves the range one place up and goes to the front; any other goes to __unguarded_linear_insert.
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
static TKey g_value;
namespace std {
template <class I, class T, class P> void __fastcall __linear_insert(I first, I last, T val, P comp);
template <class I, class T, class P> void __fastcall __unguarded_linear_insert(I last, T val, P comp);
template <> void __fastcall __unguarded_linear_insert<E*, E, C>(E* last, E val, C) { Log(2, last, last, 0, Tag(val)); g_value = val.first; while (last != g_a && Less(val, last[-1])) { *last = last[-1]; --last; } *last = val; }
}

int main()
{
    E v;
    for (g_line = 1; g_line < 20; ++g_line) {                           // a value below all
        Fill(g_line); int n = g_line; for (int i = 0; i < n; ++i) { g_a[i].first += 5; g_m[i].first += 5; }
        Put(v, 2, 77); g_calls = 0; g_destroyed = 0;
        std::__linear_insert(g_a, g_a + n, v, C());
        CHECK(g_calls == 0 && g_destroyed == 1);                        // the value itself
        for (int k = n; k > 0; --k) g_m[k] = g_m[k - 1];
        g_m[0] = v; CHECK(Same());
    }
    Fill(6); Put(g_a[0], 10, 1); Put(g_m[0], 10, 1); g_line = 100;
    Put(v, 10, 78); g_calls = 0; g_destroyed = 0;                       // equal: not below
    std::__linear_insert(g_a, g_a + 6, v, C());
    CHECK(g_calls == 1 && Call(0, 2, 6, 6, 0, 78) && g_value == 10 && g_destroyed == 2);
    Fill(3); g_a[0].first = 1; g_line = 101;
    Put(v, 0x80000000UL, 79); g_calls = 0;                              // the keys have no sign
    std::__linear_insert(g_a, g_a + 3, v, C());
    CHECK(g_calls == 1 && Call(0, 2, 3, 3, 0, 79) && g_a[0].first == 1 && Tag(g_a[0]) == 1);
    puts("0076b5d0_TEST PASS");
    return 0;
}
