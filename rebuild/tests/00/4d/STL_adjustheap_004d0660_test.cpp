// Behaviour test for 0x004D0660, std::__adjust_heap for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// The larger child rises into the hole down to a leaf, then the value is handed to __push_heap (0x004CFEB0, here the test's own) with that leaf and the first hole; lengths 1 to 8, every hole.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C less);
template <class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D top, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d0660_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

static int g_calls, g_hole, g_top; static Entry* g_first; static Entry g_value;
template <> void __fastcall std::__push_heap<Entry*, int, Entry, Less>(Entry* first, int hole, int top, Entry value, Less) { ++g_calls; g_first = first; g_hole = hole; g_top = top; g_value = value; }
int main()
{
    int key[5] = { 0 };
    do for (int n = 1; n <= 8; ++n) for (int hole = 0; hole < n; ++hole) {
        Entry e[9], want[9];
        int k[9] = { 1, key[0], key[1], key[2], key[3], key[4], 1, 2, 3 };
        for (int i = 0; i < 9; ++i) e[i] = Make(k[i] * 0.25f, i + 1);
        std::memcpy(want, e, sizeof e);
        Entry value = Make(0.5f, 77);
        int h = hole, child = 2 * h + 2;
        while (child < n) { if (want[child].first < want[child - 1].first) --child; want[h] = want[child]; h = child; child = 2 * child + 2; }
        if (child == n) { want[h] = want[child - 1]; h = child - 1; }
        g_calls = 0;
        std::__adjust_heap<Entry*, int, Entry, Less>(e, hole, n, value, Less());
        CHECK(Same(e, want, 9))
        CHECK(g_calls == 1 && g_first == e && g_hole == h && g_top == hole && Same(&g_value, &value, 1))
    } while (Next(key, 5));
    std::printf("004d0660_TEST PASS\n");
    return 0;
}
