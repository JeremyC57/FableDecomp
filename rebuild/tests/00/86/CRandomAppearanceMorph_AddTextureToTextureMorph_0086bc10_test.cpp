// Behaviour test for 0x0086BC10 CRandomAppearanceMorph::AddTextureToTextureMorph(map, original_texture, morph): the morph goes into the map, which is sorted at once and
// left unmarked.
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
class CCharString { public: void* PStringData; };
class CDefString { public: long TablePos; CDefString() { } CDefString(const CCharString& name); };
class CRandomAppearanceMorph {
public:
    class CTextureMorph { public: unsigned long NewTexture; unsigned long GroupID; };
    typedef CVectorMap<unsigned long, CTextureMorph> TTextureMorphMap;
    class CBodyPartMesh { public: long MeshIndex; long Priority; TTextureMorphMap TextureMorphs; };
    class CSkeletalMorph { public: long GroupID; CDefString Name; bool AllowVariation; };
    void AddSkeletalMorph(unsigned long group_id, const CCharString& name, bool allow_variation);
    void AddTextureMorphToBodyPart(unsigned long body_part, unsigned long original_texture, unsigned long new_texture, unsigned long group_id);
    void AddTextureMorphToMesh(unsigned long mesh_index, unsigned long original_texture, unsigned long new_texture, unsigned long group_id);
protected:
    CArray<CArray<CBodyPartMesh> > BodyParts;            // +0x00
    CArray<TTextureMorphMap> BodyPartTextureMorphs;      // +0x0C
    CVectorMap<long, CSkeletalMorph> SkeletalMorphs;     // +0x18
    TTextureMorphMap GeneralTextureMorphs;               // +0x28
    unsigned long MaxTextureGroupID;                     // +0x38
    void AddTextureToTextureMorph(TTextureMorphMap& texture_morphs, long original_texture, const CTextureMorph& morph);
    friend int main();
};
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> Element;
static void Fill(Element* p, unsigned int v) { p->first = v; p->second.NewTexture = v * 3; p->second.GroupID = v * 5; }
static bool Is(const Element* p, unsigned int v) { return p->first == v && p->second.NewTexture == v * 3 && p->second.GroupID == v * 5; }

// The landed std::sort 0x0086DD20; Update passes the map's comparator by value.
static int g_sorts = 0;
namespace std {
template <class _It, class _Compare> void __fastcall sort(_It first, _It last, _Compare compare);
template <> void __fastcall sort(Element* first, Element* last, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph>)
{
    ++g_sorts;
    for (Element* i = first; i != last; ++i)
        for (Element* j = i; j != first && j->first < (j - 1)->first; --j) { Element t = *j; *j = *(j - 1); *(j - 1) = t; }
}
}

int main()
{
    CRandomAppearanceMorph random;
    CRandomAppearanceMorph::TTextureMorphMap m;
    m._M_start = m._M_finish = m._M_end_of_storage = 0;
    m.Dirty = false;
    static const unsigned int keys[6] = { 5, 2, 9, 1, 7, 3 };
    static const unsigned int want[6] = { 1, 2, 3, 5, 7, 9 };
    int i;
    for (i = 0; i < 6; ++i) {
        Element e;
        Fill(&e, keys[i]);
        random.AddTextureToTextureMorph(m, e.first, e.second);
        if (g_sorts != i + 1 || m.Dirty) { printf("FAIL sort %d\n", i); return 1; }
    }
    if (m._M_finish - m._M_start != 6) { printf("FAIL size\n"); return 1; }
    for (i = 0; i < 6; ++i) if (!Is(m._M_start + i, want[i])) { printf("FAIL entry %d\n", i); return 1; }
    printf("0086bc10_TEST PASS\n");
    return 0;
}
