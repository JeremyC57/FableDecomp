// Behaviour test for 0x00827830, CVectorMap<long, CCountedPointer<CContainmentVolume>>::Sort. It links the row's object.
// std::sort (0x00827710, here the test's own) gets the two ends and the comparator of the map; then the map is no longer dirty, and nothing else changes.
#include <cstdio>
#include <cstring>

class CContainmentVolume;
template <class T> class CCountedPointer { public: T* Data; void* Info; };
template <class K, class V> class CKeyPairCompareLess { public: bool State; };
namespace std { template <class A, class B> struct pair { A first; B second; }; template <class I, class C> void __fastcall sort(I first, I last, C less); }
typedef CCountedPointer<CContainmentVolume> Pointer;
typedef std::pair<long, Pointer> Entry;
typedef CKeyPairCompareLess<long, Pointer> Less;
template <class K, class V, class C> class CVectorMap { public: std::pair<K, V> *First, *Last, *End; C Compare; bool Dirty; void Sort(); };
typedef CVectorMap<long, Pointer, Less> Map;
static int g_calls; static Entry *g_first, *g_last; static bool g_state, g_dirty; static Map* g_map;
template <> void __fastcall std::sort<Entry*, Less>(Entry* first, Entry* last, Less less) { ++g_calls; g_first = first; g_last = last; g_state = less.State; g_dirty = g_map->Dirty; }
#define CHECK(x) if (!(x)) { std::printf("00827830_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Entry e[8]; Map map, want; g_map = &map;
    for (int n = 0; n <= 8; ++n) for (int bits = 0; bits < 4; ++bits) {
        std::memset(&map, 0x33, sizeof map); map.First = e; map.Last = e + n; map.End = e + 8; map.Compare.State = (bits & 1) != 0; map.Dirty = (bits & 2) != 0;
        want = map; want.Dirty = false; g_calls = 0;
        map.Sort();
        CHECK(g_calls == 1 && g_first == e && g_last == e + n && g_state == ((bits & 1) != 0) && g_dirty == ((bits & 2) != 0))
        CHECK(map.First == want.First && map.Last == want.Last && map.End == want.End && map.Compare.State == want.Compare.State && !map.Dirty)
    }
    std::printf("00827830_TEST PASS\n");
    return 0;
}
