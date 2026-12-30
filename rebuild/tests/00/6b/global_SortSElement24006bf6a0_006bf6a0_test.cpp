// Behaviour test for 0x006BF6A0 std::sort, linked with the row's object: __introsort_loop with twice the binary logarithm of the length, then __final_insertion_sort; nothing for an empty range.
#include <stdio.h>
#include <string.h>

static int g_line;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d)\n", __LINE__, #c, g_line); return 1; } } while (0)
static int g_live;                                                      // strings alive
class CWideString {
public:
    CWideString() : Id(0) { ++g_live; }
    CWideString(const CWideString& other);
    ~CWideString();
    const CWideString& operator=(const CWideString& other);
    unsigned long Id;                                                   // the engine keeps a counted buffer here, the test a number
};
CWideString::CWideString(const CWideString& other) : Id(other.Id) { ++g_live; }
CWideString::~CWideString() { --g_live; Id = 0xddddddddUL; }
const CWideString& CWideString::operator=(const CWideString& other) { Id = other.Id; return *this; }
class CMusicManager {
public:
    class CRegisteredMusicEntry { public: CWideString SrcFileName; CWideString DstFileName; float Gain; float Offset; bool CacheToHD; };
};
namespace std { template <class A, class B> struct pair { A first; B second; }; }
typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> E;
template <class K, class V> class CKeyPairCompareLess { public: bool operator()(const E& a, const E& b) const { return a.first < b.first; } };
typedef CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry> C;
typedef long TKey;
static void Put(E& e, TKey key, unsigned long tag) { e.first = key; e.second.SrcFileName.Id = tag; e.second.DstFileName.Id = ~tag; e.second.Gain = (float)tag; e.second.Offset = -(float)tag; e.second.CacheToHD = (tag & 1) != 0; }
static unsigned long Tag(const E& e)
{
    unsigned long t = e.second.SrcFileName.Id;
    return e.second.DstFileName.Id == ~t && e.second.Gain == (float)t && e.second.Offset == -(float)t && e.second.CacheToHD == ((t & 1) != 0) ? t : 0xffffffffUL;
}
static TKey NextKey(unsigned long r) { return (long)((r >> 9) % 50) - ((r >> 5) & 1 ? 30 : 0); }
static int g_at;
static bool Balanced() { return g_live == g_at; }                       // every string made has gone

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
template <class I, class P> void __fastcall __insertion_sort(I first, I last, P comp);
template <class I, class T, class P> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T*, P comp);
template <class I, class P> void __fastcall __final_insertion_sort(I first, I last, P comp);
template <class I, class P> void __fastcall sort(I first, I last, P comp);
template <> void __fastcall __introsort_loop<E*, E, int, C>(E* first, E* last, E* tag, int depth, C) { Log(7, first, last, depth, tag != 0); }
template <> void __fastcall __final_insertion_sort<E*, C>(E* first, E* last, C) { Log(10, first, last, 0, 0); }
}
static int Lg(int n) { int k = 0; while (n > 1) { n /= 2; ++k; } return k; }

int main()
{
    g_at = g_live;
    for (g_line = 0; g_line <= MAX; ++g_line) {
        int n = g_line; Fill(n); g_calls = 0;
        std::sort(g_a, g_a + n, C()); CHECK(Same() && Balanced());
        if (n == 0) { CHECK(g_calls == 0); continue; }
        CHECK(g_calls == 2 && Call(0, 7, 0, n, Lg(n) * 2, 0) && Call(1, 10, 0, n, 0, 0));
    }
    puts("006bf6a0_TEST PASS");
    return 0;
}
