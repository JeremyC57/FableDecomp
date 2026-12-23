// Behaviour test for 0x0081D8A0 CVectorMap<unsigned long, CSkeletalMorphs::CEntry>::Insert(key, value): the pair goes to the end, inside the spare room and through growth, and the map is marked.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class CDefString { public: long TablePos; };
class CSkeletalMorphs { public: class CEntry { public: CDefString MorphName; short Priority; bool SupressesLowerMorphs; }; };
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
};
}
template <class K, class V> class CKeyPairCompareLess { };
template <class T> class CArray : public std::vector<T> { };
template <class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap : public CArray<std::pair<K, V> > {
public:
    C Compare;                                  // +0x0C
    bool Dirty;                                 // +0x0D
    void Insert(const K& key, const V& value);
};
typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> Element;
static void Fill(Element* p, unsigned int v) { p->first = v; p->second.MorphName.TablePos = v * 3; p->second.Priority = (short)(v * 5); p->second.SupressesLowerMorphs = (v & 2) != 0; }
static bool Is(const Element* p, unsigned int v) { return p->first == v && p->second.MorphName.TablePos == (long)(v * 3) && p->second.Priority == (short)(v * 5) && p->second.SupressesLowerMorphs == ((v & 2) != 0); }
typedef CVectorMap<unsigned long, CSkeletalMorphs::CEntry> TMap;

int main()
{
    Element block[2];
    TMap m;
    Element e;
    int i;
    m._M_start = m._M_finish = block;
    m._M_end_of_storage = block + 2;
    for (i = 0; i < 5; ++i) {
        Fill(&e, 9 - i);
        m.Dirty = false;
        m.Insert(e.first, e.second);
        if (!m.Dirty) { printf("FAIL dirty %d\n", i); return 1; }
        if (m._M_finish - m._M_start != i + 1 || (m._M_start == block) != (i < 2)) { printf("FAIL size %d\n", i); return 1; }
        if (i == 1) {                           // the vector frees the block it grows out of
            Element* p = (Element*)malloc(2 * sizeof(Element));
            memcpy(p, block, sizeof(block));
            m._M_start = p; m._M_finish = m._M_end_of_storage = p + 2;
            Fill(&e, 7);
            m.Dirty = false;
            m.Insert(e.first, e.second);
            ++i;
            if (!m.Dirty || m._M_finish - m._M_start != 3 || m._M_end_of_storage - m._M_start != 4) { printf("FAIL growth\n"); return 1; }
        }
    }
    for (i = 0; i < 5; ++i) if (!Is(m._M_start + i, 9 - i)) { printf("FAIL entry %d\n", i); return 1; }
    printf("0081d8a0_TEST PASS\n");
    return 0;
}
