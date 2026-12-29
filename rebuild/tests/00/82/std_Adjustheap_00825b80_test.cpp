// Behaviour test for 0x00825B80, std::__adjust_heap for pairs of a number and a CCountedPointer<CContainmentVolume>. It links the row's object.
// The larger child rises into the hole down to a leaf, then the value is handed to __push_heap (0x00825270, here the test's own) with that leaf and the first hole. Keys, objects and counts are compared.
// The last use of an object, in the hole or in the value itself: the object is deleted once, its count block once.
#include <cstdio>
#include <cstring>

class CContainmentVolume;
struct Count { unsigned long Users; void (__fastcall* Delete)(void*); void* Data; };
template <class T> class CCountedPointer { public:
    T* Data; Count* Info;
    CCountedPointer() : Data(0), Info(0) { }
    CCountedPointer(const CCountedPointer& o) : Data(o.Data), Info(o.Info) { if (Info) ++Info->Users; }
    ~CCountedPointer() { if (Info) --Info->Users; }      // the test keeps a use of its own of every count
private:
    CCountedPointer& operator=(const CCountedPointer&);
};
template <class K, class V> class CKeyPairCompareLess { };
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D length, T value, C less);
template <class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D top, T value, C less);
}
typedef CCountedPointer<CContainmentVolume> Pointer;
typedef std::pair<long, Pointer> Entry;
typedef CKeyPairCompareLess<long, Pointer> Less;

static int g_deleted; static void* g_data;
static void __fastcall Deleted(void* data) { ++g_deleted; g_data = data; }
static Count g_count[8];                                  // object i has the address 0x1000 + 16 * i
static void Set(Entry& e, long key, int object) { e.first = key; if (e.second.Info) --e.second.Info->Users; e.second.Data = object < 0 ? 0 : (CContainmentVolume*)(0x1000 + 16 * object); e.second.Info = object < 0 ? 0 : &g_count[object]; if (object >= 0) ++g_count[object].Users; }
static void Start() { for (int i = 0; i < 8; ++i) { g_count[i].Users = 100; g_count[i].Delete = Deleted; g_count[i].Data = 0; } g_deleted = 0; g_data = 0; }
struct Plain { long Key; int Object; };
static bool Is(const Entry& e, const Plain& p) { return e.first == p.Key && e.second.Data == (p.Object < 0 ? 0 : (CContainmentVolume*)(0x1000 + 16 * p.Object)) && e.second.Info == (p.Object < 0 ? 0 : &g_count[p.Object]); }
static bool Users(const Plain* p, int n, int more) { for (int o = 0; o < 8; ++o) { unsigned long want = 100 + (o == more); for (int i = 0; i < n; ++i) want += p[i].Object == o; if (g_count[o].Users != want) return false; } return g_deleted == 0; }

#define CHECK(x) if (!(x)) { std::printf("00825b80_TEST FAIL line %d\n", __LINE__); return 1; }
static int g_freed; static void* g_block;
void __cdecl operator delete(void* p) { if (p == g_block) ++g_freed; }
static int g_calls, g_hole, g_top; static Entry* g_first; static Plain g_value; static bool g_is;
template <> void __fastcall std::__push_heap<Entry*, int, Entry, Less>(Entry* first, int hole, int top, Entry value, Less) { ++g_calls; g_first = first; g_hole = hole; g_top = top; g_is = Is(value, g_value); }
int main()
{
    static const long keys[3][8] = { { 6, 4, 5, -1, 3, 5, 0, -2 }, { 1, 2, 2, 7, 7, 1, 9, 9 }, { -9, -5, -7, -5, -6, -8, -7, 1 } };
    for (int k = 0; k < 3; ++k) for (int n = 1; n <= 7; ++n) for (int hole = 0; hole < n; ++hole) {
        Start();
        { Entry e[8], value; Plain want[8];
        for (int i = 0; i < 8; ++i) { want[i].Key = keys[k][i]; want[i].Object = i == 3 || i == 7 ? -1 : i; Set(e[i], want[i].Key, want[i].Object); }
        Set(value, 4, 7); g_value.Key = 4; g_value.Object = 7;
        int h = hole, child = 2 * h + 2;
        while (child < n) { if (want[child].Key < want[child - 1].Key) --child; want[h] = want[child]; h = child; child = 2 * child + 2; }
        if (child == n) { want[h] = want[child - 1]; h = child - 1; }
        g_calls = 0;
        std::__adjust_heap<Entry*, int, Entry, Less>(e, hole, n, value, Less());
        for (int j = 0; j < 8; ++j) CHECK(Is(e[j], want[j]))
        CHECK(Users(want, 8, 7) && g_calls == 1 && g_first == e && g_hole == h && g_top == hole && g_is) }
        CHECK(Users(0, 0, -1))
    }
    for (int place = 0; place < 3; ++place) {                // the last use: in the hole under a pair of children, in the hole over a single child, in the value itself
        Start(); Count last = { 1, Deleted, &g_block }; g_block = &last; g_freed = 0;
        Entry e[3]; { Entry value; e[0].first = 1; e[0].second.Data = (CContainmentVolume*)0x2000; e[0].second.Info = &last; Set(e[1], 2, 0); Set(e[2], 3, 1); Set(value, 7, 2);
        g_value.Key = 7; g_value.Object = 2; g_calls = 0;
        if (place == 2) { e[0].second.Info = 0; Set(value, 7, -1); value.second.Data = (CContainmentVolume*)0x3000; value.second.Info = &last; last.Users = 0; }
        std::__adjust_heap<Entry*, int, Entry, Less>(e, 0, place == 0 ? 3 : 2, value, Less());
        CHECK(g_calls == 1 && g_hole == (place == 0 ? 2 : 1) && (place == 2 || g_is))
        CHECK(g_deleted == 1 && g_freed == 1 && g_data == &g_block && last.Users == 0 && e[0].first == (place == 0 ? 3 : 2) && e[0].second.Info == &g_count[place == 0])
        if (place == 2) value.second.Info = 0; }
    }
    std::printf("00825b80_TEST PASS\n");
    return 0;
}
