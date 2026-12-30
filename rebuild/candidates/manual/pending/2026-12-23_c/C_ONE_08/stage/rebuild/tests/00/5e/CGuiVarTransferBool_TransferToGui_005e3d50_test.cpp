// Test for 0x005E3D50 CVectorMap<unsigned long, CAnimationEntry>::Sort: one std::sort of all elements with the comparator of the map, then the dirty mark goes. The row's object is linked; the sort 0x005E3CD0 is defined here.
#include <cstdio>
class CAnimationEntry { public: long Words[3]; };
namespace std {
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class Iter, class Compare> void __fastcall sort(Iter first, Iter last, Compare comp);
}
template <class K, class V> class CKeyPairCompareLess { public: char Value; };   // one byte; the test keeps a number in it
template <class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap {
public:
    std::pair<K, V>* Start; std::pair<K, V>* Finish; std::pair<K, V>* End;
    C Compare;                                                                  // +0x0C
    bool Dirty;                                                                 // +0x0D
    void Sort();                                                                // the row (linked)
};
typedef CVectorMap<unsigned long, CAnimationEntry > CMap;
typedef std::pair<unsigned long, CAnimationEntry > CEntry;
static CMap* g_map; static int g_calls; static CEntry* g_first; static CEntry* g_last; static char g_value; static bool g_dirtyThen;
template <> void __fastcall std::sort(CEntry* first, CEntry* last, CKeyPairCompareLess<unsigned long, CAnimationEntry > comp)
{
    ++g_calls; g_first = first; g_last = last; g_value = comp.Value; g_dirtyThen = g_map->Dirty;
}
int main()
{
    CEntry* at = (CEntry*)0x11112220; CMap map; g_map = &map;
    for (int n = 0; n < 4; ++n) for (int dirty = 0; dirty < 2; ++dirty) {
        g_calls = 0; map.Start = at; map.Finish = at + n; map.End = at + 5; map.Compare.Value = (char)(0x35 + n); map.Dirty = dirty != 0;
        map.Sort();
        if (g_calls != 1 || g_first != at || g_last != at + n || g_value != 0x35 + n || g_dirtyThen != (dirty != 0)      // the mark goes after the sort
            || map.Dirty || map.Start != at || map.Finish != at + n || map.End != at + 5 || map.Compare.Value != 0x35 + n) {
            std::printf("005e3d50_TEST FAIL n=%d dirty=%d calls=%d\n", n, dirty, g_calls);
            return 1;
        }
    }
    std::printf("005e3d50_TEST PASS\n");
    return 0;
}
