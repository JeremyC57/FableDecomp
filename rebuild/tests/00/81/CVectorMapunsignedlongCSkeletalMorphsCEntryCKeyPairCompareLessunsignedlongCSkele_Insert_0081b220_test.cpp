// Behaviour test for 0x0081B220 CSkeletalMorphs::Add(type, entry): the entry goes into the map, which is sorted at once and left unmarked.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
class CDefString { public: long TablePos; };
class CSkeletalMorphs {
public:
    class CEntry { public: CDefString MorphName; short Priority; bool SupressesLowerMorphs; };
    void Add(unsigned long type, const CEntry& entry);
    CVectorMap<unsigned long, CEntry> Morphs;
};
typedef std::pair<unsigned long, CSkeletalMorphs::CEntry> Element;
static void Fill(Element* p, unsigned int v) { p->first = v; p->second.MorphName.TablePos = v * 3; p->second.Priority = (short)(v * 5); p->second.SupressesLowerMorphs = (v & 2) != 0; }
static bool Is(const Element* p, unsigned int v) { return p->first == v && p->second.MorphName.TablePos == (long)(v * 3) && p->second.Priority == (short)(v * 5) && p->second.SupressesLowerMorphs == ((v & 2) != 0); }

// The landed std::sort 0x0081E0F0; Update passes the map's comparator by value.
static int g_sorts = 0;
namespace std {
template <class _It, class _Compare> void __fastcall sort(_It first, _It last, _Compare compare);
template <> void __fastcall sort(Element* first, Element* last, CKeyPairCompareLess<unsigned long, CSkeletalMorphs::CEntry>)
{
    ++g_sorts;
    for (Element* i = first; i != last; ++i)
        for (Element* j = i; j != first && j->first < (j - 1)->first; --j) { Element t = *j; *j = *(j - 1); *(j - 1) = t; }
}
}

int main()
{
    CSkeletalMorphs morphs;
    CVectorMap<unsigned long, CSkeletalMorphs::CEntry>& m = morphs.Morphs;
    m._M_start = m._M_finish = m._M_end_of_storage = 0;
    m.Dirty = false;
    static const unsigned int keys[6] = { 5, 2, 9, 1, 7, 3 };
    static const unsigned int want[6] = { 1, 2, 3, 5, 7, 9 };
    int i;
    for (i = 0; i < 6; ++i) {
        Element e;
        Fill(&e, keys[i]);
        morphs.Add(e.first, e.second);
        if (g_sorts != i + 1 || m.Dirty) { printf("FAIL sort %d\n", i); return 1; }
    }
    if (m._M_finish - m._M_start != 6) { printf("FAIL size\n"); return 1; }
    for (i = 0; i < 6; ++i) if (!Is(m._M_start + i, want[i])) { printf("FAIL entry %d\n", i); return 1; }
    printf("0081b220_TEST PASS\n");
    return 0;
}
