// Links the row object: CWoundMorphs::GetPWoundWithIndex sorts a changed map first and then gives the entry of the index, or none.
#include <stdio.h>
#include <string.h>
enum EBodyLocation { BODY_LOCATION_NONE = 0 };
namespace std { template<class A, class B> struct pair { A first; B second; }; template<class I, class C> void __fastcall sort(I first, I last, C comp); }
template<class K, class V> class CKeyPairCompareLess { public: bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; } };
template<class K, class V, class C> class CVectorMap { public: typedef std::pair<K, V> P; P *First, *Last, *End; C Compare; bool Dirty; const P* LowerBound(const K& key) const; const P* UpperBound(const K& key) const; };
class CWoundMorphs { public: class CEntry { public: long words[10]; };
    const CEntry* GetPRandomWoundForLocation(EBodyLocation location, unsigned long& seed, long& index) const; const CEntry* GetPWoundWithIndex(long index) const; };
typedef CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> Less; typedef CVectorMap<EBodyLocation, CWoundMorphs::CEntry, Less> Map; typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> Pair;
static int g_sorts, g_bad; static Pair *g_first, *g_last;
template<class I, class C> void __fastcall std::sort(I first, I last, C comp)
{
    ++g_sorts; if (first != g_first || last != g_last) ++g_bad;
    for (I i = first; i != last; ++i) for (I k = i; k != first && comp(*k, k[-1]); --k) { Pair t = *k; *k = k[-1]; k[-1] = t; }
}
template void __fastcall std::sort<Pair*, Less>(Pair*, Pair*, Less);
static void Fill(Map& map, Pair* list) { static const int keys[7] = { 6, 2, 4, 2, 9, 2, 4 }; for (int i = 0; i < 7; ++i) { list[i].first = (EBodyLocation)keys[i]; for (int k = 0; k < 10; ++k) list[i].second.words[k] = 100 * i + k; }
    map.First = g_first = list; map.Last = g_last = list + 7; map.End = list + 7; map.Dirty = true; }
#define CHECK(x) if (!(x)) { printf("00757930_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Pair list[9]; static Map map; Fill(map, list); const CWoundMorphs* self = (const CWoundMorphs*)&map;
    CHECK(sizeof(Pair) == 0x2c)
    static const int order[7] = { 1, 3, 5, 2, 6, 0, 4 };                       // the keys 2 2 2 4 4 6 9
    for (int i = 0; i < 7; ++i) { const CWoundMorphs::CEntry* e = self->GetPWoundWithIndex(i); CHECK(e == &list[i].second && e->words[3] == 100 * order[i] + 3) }
    CHECK(g_sorts == 1 && !map.Dirty)
    CHECK(self->GetPWoundWithIndex(7) == 0 && self->GetPWoundWithIndex(-1) == 0 && self->GetPWoundWithIndex(1000) == 0)
    map.Last = g_last = list; map.Dirty = true; CHECK(self->GetPWoundWithIndex(0) == 0 && g_sorts == 2 && !map.Dirty && g_bad == 0)
    printf("00757930_TEST PASS\n");
    return 0;
}
