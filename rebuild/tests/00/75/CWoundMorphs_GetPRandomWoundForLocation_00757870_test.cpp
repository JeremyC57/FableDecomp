// Links the row object: CWoundMorphs::GetPRandomWoundForLocation sorts a changed map first and then picks one of the entries of the location by the next number of the seed.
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

template<class K, class V, class C> const std::pair<K, V>* CVectorMap<K, V, C>::LowerBound(const K& key) const { if (Dirty) ++g_bad; P* p = First; while (p != Last && p->first < key) ++p; return p; }
template<class K, class V, class C> const std::pair<K, V>* CVectorMap<K, V, C>::UpperBound(const K& key) const { if (Dirty) ++g_bad; P* p = First; while (p != Last && !(key < p->first)) ++p; return p; }
template class CVectorMap<EBodyLocation, CWoundMorphs::CEntry, Less>;
static unsigned long g_in, g_out; static int g_rolls;
long __fastcall GFROR13(unsigned long value) { g_in = value; ++g_rolls; return (long)g_out; }
#define CHECK(x) if (!(x)) { printf("00757870_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Pair list[9]; static Map map; Fill(map, list); const CWoundMorphs* self = (const CWoundMorphs*)&map; unsigned long seed = 5; long index = 77; int i;
    CHECK(self->GetPRandomWoundForLocation((EBodyLocation)3, seed, index) == 0 && seed == 5 && index == 77 && g_rolls == 0 && g_sorts == 1 && !map.Dirty)
    for (i = 0; i < 6; ++i) {
        seed = 5 + i; g_out = 0xFFFFFFF0u + i;                                 // a big number: the division is one without sign
        CHECK(self->GetPRandomWoundForLocation((EBodyLocation)2, seed, index) == &list[(0xFFFFFFF0u + i) % 3].second && index == (long)((0xFFFFFFF0u + i) % 3))
        CHECK(seed == g_out && g_in == (5 + i) * 0x24a1 + 0x24df && g_rolls == i + 1)
    }
    g_out = 7; CHECK(self->GetPRandomWoundForLocation((EBodyLocation)4, seed, index) == &list[4].second && index == 4)
    CHECK(self->GetPRandomWoundForLocation((EBodyLocation)9, seed, index) == &list[6].second && index == 6)
    CHECK(self->GetPRandomWoundForLocation((EBodyLocation)10, seed, index) == 0 && index == 6 && g_sorts == 1 && g_bad == 0)
    printf("00757870_TEST PASS\n");
    return 0;
}
