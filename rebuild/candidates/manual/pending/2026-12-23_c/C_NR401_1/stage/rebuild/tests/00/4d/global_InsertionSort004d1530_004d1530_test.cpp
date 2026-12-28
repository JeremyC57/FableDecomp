// Behaviour test for 0x004D1530, std::__insertion_sort for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// Each record from the second on is handed by value to __linear_insert (0x004D1000, here the test's own, which sorts it in); an empty range gives no call. All arrangements of five keys end sorted.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class C> void __fastcall __insertion_sort(I first, I last, C less);
template <class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d1530_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

static int g_calls; static Entry* g_first; static bool g_ok;
template <> void __fastcall std::__linear_insert<Entry*, Entry, Less>(Entry* first, Entry* last, Entry value, Less)
{
    ++g_calls; g_ok = g_ok && first == g_first && last == first + g_calls && Same(&value, last, 1);
    while (last != first && value.first < last[-1].first) { last[0] = last[-1]; --last; }
    *last = value;
}
int main()
{
    int key[5] = { 0 };
    do for (int n = 0; n <= 5; ++n) {
        Entry e[7], want[7];
        e[0] = Make(9.0f, 99); for (int i = 0; i < 6; ++i) e[1 + i] = Make((i < 5 ? key[i] : 0) * 0.5f, i + 1);
        std::memcpy(want, e, sizeof e);
        for (int i = 2; i <= n; ++i) { Entry v = want[i]; int at = i; while (at > 1 && v.first < want[at - 1].first) { want[at] = want[at - 1]; --at; } want[at] = v; }
        g_calls = 0; g_first = e + 1; g_ok = true;
        std::__insertion_sort<Entry*, Less>(e + 1, e + 1 + n, Less());
        CHECK(g_ok && g_calls == (n < 2 ? 0 : n - 1) && Same(e, want, 7))
    } while (Next(key, 5));
    std::printf("004d1530_TEST PASS\n");
    return 0;
}
