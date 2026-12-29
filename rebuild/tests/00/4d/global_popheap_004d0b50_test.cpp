// Behaviour test for 0x004D0B50, std::__pop_heap for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// The first record goes to the result place, then __adjust_heap (0x004D0660, here the test's own) gets the first place, hole 0, the length and the value.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class C, class D> void __fastcall __pop_heap(I first, I last, I result, T value, C less, D* distance);
template <class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d0b50_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

static int g_calls, g_hole, g_length; static Entry* g_first; static Entry g_value, g_seen;
template <> void __fastcall std::__adjust_heap<Entry*, int, Entry, Less>(Entry* first, int hole, int length, Entry value, Less) { ++g_calls; g_first = first; g_hole = hole; g_length = length; g_value = value; g_seen = first[5]; }
int main()
{
    for (int n = 1; n <= 5; ++n) {
        Entry e[7], want[7];
        for (int i = 0; i < 7; ++i) want[i] = e[i] = Make(9.0f - i, i + 1);
        want[5] = e[0];
        Entry value = Make(2.5f, 77);
        g_calls = 0;
        std::__pop_heap<Entry*, Entry, Less, int>(e, e + n, e + 5, value, Less(), 0);
        CHECK(Same(e, want, 7))
        CHECK(g_calls == 1 && g_first == e && g_hole == 0 && g_length == n && Same(&g_value, &value, 1) && Same(&g_seen, want, 1))
    }
    std::printf("004d0b50_TEST PASS\n");
    return 0;
}
