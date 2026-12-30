// Behaviour test for 0x00769EA0 std::__copy_backward, linked with the row's object: the elements are assigned from the last to the first, so that a range may move up over itself; the place of the first copy is returned, tables stay.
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
template <class R, class B, class N> B __fastcall __copy_backward(R first, R last, B result, const random_access_iterator_tag&, N*);
}

int main()
{
    for (g_line = 0; g_line < 30; ++g_line) {
        int n = g_line, up = 1 + g_line % 3; Fill(n); g_destroyed = 0;
        void* table = *(void**)&g_a[n].second; *(void**)&g_a[n].second = (void*)0x1234;   // the table of an element that is written stays as it is
        E* r = std::__copy_backward(g_a, g_a + n, g_a + n + up, std::random_access_iterator_tag(), (int*)0);
        CHECK(*(void**)&g_a[n].second == (void*)0x1234); *(void**)&g_a[n].second = table;
        for (int i = n; i-- > 0; ) g_m[i + up] = g_m[i];
        CHECK(r == g_a + up && Same() && g_destroyed == 0);
    }
    puts("00769ea0_TEST PASS");
    return 0;
}
