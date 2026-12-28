// Behaviour test for 0x004CFD40, std::__unguarded_linear_insert for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// A value is put into a sorted run below it: every larger record moves up one place, equal keys keep their order, no record outside the run changes.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class C> void __fastcall __unguarded_linear_insert(I last, T value, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004cfd40_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

int main()
{
    if (sizeof(Entry) != 28) return 3;
    int key[4] = { 0 };
    do {
        if (key[0] > key[1] || key[1] > key[2]) continue;
        Entry e[6], want[6];
        e[0] = Make(-1.0f, 99); for (int i = 0; i < 3; ++i) e[1 + i] = Make(key[i] * 0.5f, i + 1); e[4] = Make(7.0f, 50); e[5] = Make(8.0f, 51);
        std::memcpy(want, e, sizeof e);
        Entry value = Make(key[3] * 0.5f, 77);
        int at = 4; while (value.first < want[at - 1].first) { want[at] = want[at - 1]; --at; } want[at] = value;
        std::__unguarded_linear_insert<Entry*, Entry, Less>(e + 4, value, Less());
        CHECK(Same(e, want, 6))
    } while (Next(key, 4));
    std::printf("004cfd40_TEST PASS\n");
    return 0;
}
