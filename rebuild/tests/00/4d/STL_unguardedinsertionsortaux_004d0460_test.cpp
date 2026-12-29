// Behaviour test for 0x004D0460, std::__unguarded_insertion_sort_aux for the camera tags of a subtitled message (records of a float key and six words). It links the row's object.
// Behind a smallest record every arrangement of five keys is sorted; equal keys keep their order and the record behind the end stays.
#include <cstdio>
#include <cstring>

class CSubtitledMessage { public: class CCameraTag { public: long Part[6]; }; };
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C less);
}
typedef CSubtitledMessage::CCameraTag Tag;
typedef std::pair<float, Tag> Entry;
typedef CKeyPairCompareLess<float, Tag> Less;

static Entry Make(float key, long mark) { Entry e; e.first = key; for (int i = 0; i < 6; ++i) e.second.Part[i] = mark * 16 + i; return e; }
static bool Same(const Entry* a, const Entry* b, int n) { return std::memcmp(a, b, n * sizeof(Entry)) == 0; }

#define CHECK(x) if (!(x)) { std::printf("004d0460_TEST FAIL line %d\n", __LINE__); return 1; }
// the next of all arrangements of n keys out of 0 .. 3
static bool Next(int* key, int n) { for (int i = 0; i < n; ++i) { if (++key[i] < 4) return true; key[i] = 0; } return false; }

int main()
{
    int key[5] = { 0 };
    do for (int n = 0; n <= 5; ++n) {
        Entry e[7], want[7];
        e[0] = Make(-1.0f, 99); for (int i = 0; i < 5; ++i) e[1 + i] = Make(key[i] * 0.5f, i + 1); e[6] = Make(0.25f, 50);
        std::memcpy(want, e, sizeof e);
        for (int i = 1; i <= n; ++i) { Entry v = want[i]; int at = i; while (v.first < want[at - 1].first) { want[at] = want[at - 1]; --at; } want[at] = v; }
        std::__unguarded_insertion_sort_aux<Entry*, Entry, Less>(e + 1, e + 1 + n, 0, Less());
        CHECK(Same(e, want, 7))
    } while (Next(key, 5));
    std::printf("004d0460_TEST PASS\n");
    return 0;
}
