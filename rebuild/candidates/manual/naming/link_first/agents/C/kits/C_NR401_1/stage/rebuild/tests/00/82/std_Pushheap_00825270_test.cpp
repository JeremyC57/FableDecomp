// Behaviour test for 0x00825270, std::__push_heap for pairs of a number and a CCountedPointer<CContainmentVolume>. It links the row's object.
// For every hole and every top above it the value rises as long as its parent is smaller. Keys, objects and counts are compared; a pointer without an object is among them.
// The last use of an object, in a record that a parent overwrites, in the place of the value, or in the value itself: the object is deleted once, its count block once.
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

#define CHECK(x) if (!(x)) { std::printf("00825270_TEST FAIL line %d\n", __LINE__); return 1; }
static int g_freed; static void* g_block;
void __cdecl operator delete(void* p) { if (p == g_block) ++g_freed; }
int main()
{
    for (int hole = 0; hole < 7; ++hole) for (int top = 0; top <= hole; ++top) for (long key = -3; key <= 7; ++key) {
        Start();
        { Entry e[7], value; Plain want[7]; static const long keys[7] = { 6, 4, 5, -1, 3, 5, 0 };
        for (int i = 0; i < 7; ++i) { want[i].Key = keys[i]; want[i].Object = i == 3 ? -1 : i; Set(e[i], keys[i], want[i].Object); }
        Set(value, key, 7);
        int h = hole; while (h > top && want[(h - 1) / 2].Key < key) { want[h] = want[(h - 1) / 2]; h = (h - 1) / 2; } want[h].Key = key; want[h].Object = 7;
        std::__push_heap<Entry*, int, Entry, Less>(e, hole, top, value, Less());
        for (int j = 0; j < 7; ++j) CHECK(Is(e[j], want[j]))
        CHECK(Users(want, 7, 7)) }
        CHECK(Users(0, 0, -1))
    }
    for (int place = 0; place < 4; ++place) {                // the last use: in a record that a parent overwrites, in the place of the value, in the value itself; 3: a value without an object
        Start(); Count last = { 1, Deleted, &g_block }; g_block = &last; g_freed = 0;
        Entry e[2]; { Entry value; Set(value, 2, place == 3 ? -1 : 0); Entry& old = e[place == 0]; Set(e[place != 0], 1, 1);
        old.first = place == 0 ? 5 : 1; old.second.Data = (CContainmentVolume*)0x2000; old.second.Info = &last;
        if (place == 2) { Set(value, 2, -1); value.second.Data = (CContainmentVolume*)0x3000; value.second.Info = &last; last.Users = 0; }
        std::__push_heap<Entry*, int, Entry, Less>(e, place == 0, 0, value, Less());
        CHECK(g_deleted == 1 && g_freed == 1 && g_data == &g_block && last.Users == 0 && e[0].first == 2)
        if (place == 0) CHECK(e[1].first == 1 && e[1].second.Info == &g_count[1] && g_count[1].Users == 101)
        if (place < 2) CHECK(e[0].second.Info == &g_count[0] && g_count[0].Users == 102)
        if (place == 3) CHECK(e[0].second.Info == 0 && e[0].second.Data == 0)
        if (place == 2) { value.second.Info = 0; e[0].second.Info = 0; } }
    }
    std::printf("00825270_TEST PASS\n");
    return 0;
}
