// Behaviour test for 0x004CFEB0, std::__push_heap for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// For every heap of seven records, every hole and every top above it the value rises as long as its parent is smaller; the result is compared record by record.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D top, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004cfeb0_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

int main()
{
    int key[3] = { 0 };
    do {
        for (int hole = 0; hole < 7; ++hole) for (int top = 0; top <= hole; ++top) {
            Entry e[8], want[8];
            int k[8] = { key[0] + 2, key[0], key[1], key[2], 1, 2, 0, 3 };
            for (int i = 0; i < 8; ++i) e[i] = Make(k[i] * 0.25f, i + 1);
            std::memcpy(want, e, sizeof e);
            Entry value = Make(key[2] * 0.25f + 0.25f, 77);
            int h = hole; while (h > top && want[(h - 1) / 2].first < value.first) { want[h] = want[(h - 1) / 2]; h = (h - 1) / 2; } want[h] = value;
            std::__push_heap<Entry*, int, Entry, Less>(e, hole, top, value, Less());
            CHECK(Same(e, want, 8))
        }
    } while (Next(key, 3));
    std::printf("004cfeb0_TEST PASS\n");
    return 0;
}
