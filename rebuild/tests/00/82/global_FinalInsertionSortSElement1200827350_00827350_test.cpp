// Behaviour test for 0x00827350, std::__final_insertion_sort for pairs of a number and a CCountedPointer<CContainmentVolume>. It links the row's object.
// A range of more than 16 records gives __insertion_sort the first 16 and __unguarded_insertion_sort_aux the rest; a shorter one goes to __insertion_sort whole. Both (0x008270E0 and 0x00825B40) are the test's own.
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
template <class I, class C> void __fastcall __final_insertion_sort(I first, I last, C less);
template <class I, class C> void __fastcall __insertion_sort(I first, I last, C less);
template <class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C less);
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

#define CHECK(x) if (!(x)) { std::printf("00827350_TEST FAIL line %d\n", __LINE__); return 1; }
static int g_whole, g_rest, g_order; static Entry *g_a, *g_b, *g_c, *g_d, *g_type;
template <> void __fastcall std::__insertion_sort<Entry*, Less>(Entry* first, Entry* last, Less) { ++g_whole; g_order = g_order * 10 + 1; g_a = first; g_b = last; }
template <> void __fastcall std::__unguarded_insertion_sort_aux<Entry*, Entry, Less>(Entry* first, Entry* last, Entry* type, Less) { ++g_rest; g_order = g_order * 10 + 2; g_c = first; g_d = last; g_type = type; }
int main()
{
    Entry e[40];
    for (int n = 0; n <= 40; ++n) {
        g_whole = g_rest = g_order = 0;
        std::__final_insertion_sort<Entry*, Less>(e, e + n, Less());
        if (n <= 16) CHECK(g_order == 1 && g_a == e && g_b == e + n)
        if (n > 16) CHECK(g_order == 12 && g_a == e && g_b == e + 16 && g_c == e + 16 && g_d == e + n && g_type == 0)
    }
    std::printf("00827350_TEST PASS\n");
    return 0;
}
