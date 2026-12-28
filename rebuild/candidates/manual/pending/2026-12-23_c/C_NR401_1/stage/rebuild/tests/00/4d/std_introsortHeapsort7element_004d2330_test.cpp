// Behaviour test for 0x004D2330, std::__introsort_loop for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// The two callees are the test's own: __unguarded_partition with a copy of the median of the first, the middle and the last record, and __partial_sort when the depth is used up.
// Ranges of 0 to 40 records with every depth from 0 to 6: no record is lost, a range up to 16 is left alone, and a plain insertion sort afterwards never moves a record by more than 16 places.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class D, class C> void __fastcall __introsort_loop(I first, I last, T* type, D depth, C less);
template <class I, class T, class C> void __fastcall __partial_sort(I first, I middle, I last, T* type, C less);
template <class I, class T, class C> I __fastcall __unguarded_partition(I first, I last, T pivot, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d2330_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

static int g_partial, g_split; static bool g_ok;
static const Entry& Median(const Entry& a, const Entry& b, const Entry& c) { float x = a.first, y = b.first, z = c.first; return x < y ? (y < z ? b : x < z ? c : a) : (x < z ? a : y < z ? c : b); }
template <> void __fastcall std::__partial_sort<Entry*, Entry, Less>(Entry* first, Entry* middle, Entry* last, Entry* type, Less)
{
    ++g_partial; g_ok = g_ok && middle == last && last - first > 16 && type == 0;
    for (Entry* i = first; i != last; ++i) { Entry v = *i; Entry* at = i; while (at != first && v.first < at[-1].first) { at[0] = at[-1]; --at; } *at = v; }
}
template <> Entry* __fastcall std::__unguarded_partition<Entry*, Entry, Less>(Entry* first, Entry* last, Entry pivot, Less)
{
    ++g_split; g_ok = g_ok && last - first > 16 && Same(&pivot, &Median(*first, first[(last - first) / 2], last[-1]), 1);
    for (;;) {
        while (first->first < pivot.first) ++first;
        --last; while (pivot.first < last->first) --last;
        if (!(first < last)) return first;
        Entry t = *first; *first = *last; *last = t; ++first;
    }
}
int main()
{
    for (int kind = 0; kind < 4; ++kind) for (int n = 0; n <= 40; ++n) for (int depth = 0; depth <= 6; ++depth) {
        Entry e[42], old[42]; bool seen[42]; int i;
        for (i = 0; i < 42; ++i) { e[i] = Make((float)(kind == 0 ? i : kind == 1 ? 60 - i : kind == 2 ? i * 17 % 41 : i % 3), i + 1); seen[i] = false; }
        std::memcpy(old, e, sizeof e);
        g_partial = g_split = 0; g_ok = true;
        std::__introsort_loop<Entry*, Entry, int, Less>(e + 1, e + 1 + n, 0, depth, Less());
        CHECK(g_ok && Same(e, old, 1) && Same(e + 1 + n, old + 1 + n, 41 - n))
        if (n <= 16) CHECK(g_partial == 0 && g_split == 0 && Same(e, old, 42))
        if (n > 16 && depth == 0) CHECK(g_partial == 1 && g_split == 0)
        if (n > 16 && depth > 0) CHECK(g_split >= 1)
        for (i = 1; i <= n; ++i) { int mark = (int)(e[i].second.Part[0] / 16) - 1; CHECK(mark >= 1 && mark <= n && !seen[mark] && Same(e + i, old + mark, 1)) seen[mark] = true; }
        for (i = 1; i <= n; ++i) { int smaller = 0; for (int j = i + 1; j <= n; ++j) if (e[j].first < e[i].first) ++smaller; CHECK(smaller < 16) }
    }
    std::printf("004d2330_TEST PASS\n");
    return 0;
}
