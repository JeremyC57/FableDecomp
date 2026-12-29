// Links the row object: the binary search over the 44-byte entries of a CVectorMap keyed by a signed long.
#include <stdio.h>
#include <string.h>
enum EBodyLocation { NONE };
class CWoundMorphs { public: class CEntry { public: long words[10]; }; };
namespace std { template<class A, class B> struct pair { A first; B second; }; }
template<class K, class V> class CKeyPairCompareLess {};

template<class K, class V, class C> class CVectorMap { public: const std::pair<K, V>* UpperBound(const K& key) const; };
typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> TEntry;
typedef CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> > TMap;
static TEntry g_entries[5];
static int Find(long key, int count = 5)
{
    const TEntry* map[4] = { g_entries, g_entries + count, 0, 0 };
    EBodyLocation k = (EBodyLocation)key;
    return (int)(((const TMap*)map)->UpperBound(k) - g_entries);
}
#define CHECK(x) if (!(x)) { printf("00758570_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static const long keys[5] = { -7, 2, 2, 9, 40 };
    CHECK(sizeof(TEntry) == 44)
    for (int i = 0; i < 5; ++i) g_entries[i].first = (EBodyLocation)keys[i];
    CHECK(Find(-100) == 0 && Find(-7) == 1 && Find(-8) == 0 && Find(2) == 3 && Find(3) == 3 && Find(9) == 4 && Find(8) == 3)
    CHECK(Find(40) == 5 && Find(39) == 4 && Find(2, 0) == 0 && Find(9, 1) == 1 && Find(2, 2) == 2)
    printf("00758570_TEST PASS\n");
    return 0;
}
