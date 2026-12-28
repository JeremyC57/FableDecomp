// Behaviour test for 0x004D1000, std::__linear_insert for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// A value smaller than the first record moves the whole run up one place and becomes the first; any other goes to __unguarded_linear_insert (0x004CFD40, here the test's own).
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class C> void __fastcall __linear_insert(I first, I last, T value, C less);
template <class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d1000_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

static int g_calls; static Entry* g_last; static Entry g_value;
template <> void __fastcall std::__unguarded_linear_insert<Entry*, Entry, Less>(Entry* last, Entry value, Less) { ++g_calls; g_last = last; g_value = value; }
int main()
{
    int key[2] = { 0 };
    do for (int n = 0; n <= 4; ++n) {
        Entry e[7], want[7];
        for (int i = 0; i < 7; ++i) want[i] = e[i] = Make(i == 0 ? -5.0f : key[0] + 0.5f * i, i + 1);
        Entry value = Make(key[1] + 0.5f, 77);
        bool front = value.first < e[1].first;
        if (front) { for (int i = n; i > 0; --i) want[1 + i] = want[i]; want[1] = value; }
        g_calls = 0;
        std::__linear_insert<Entry*, Entry, Less>(e + 1, e + 1 + n, value, Less());
        CHECK(Same(e, want, 7))
        CHECK(front ? g_calls == 0 : g_calls == 1 && g_last == e + 1 + n && Same(&g_value, &value, 1))
    } while (Next(key, 2));
    std::printf("004d1000_TEST PASS\n");
    return 0;
}
