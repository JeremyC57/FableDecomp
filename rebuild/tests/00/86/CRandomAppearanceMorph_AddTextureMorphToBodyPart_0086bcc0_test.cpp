// Behaviour test for 0x0086BCC0 CRandomAppearanceMorph::AddTextureMorphToBodyPart(body_part, original_texture, new_texture, group_id): one morph for the map of that body
// part; the highest group id is kept.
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

// The landed function it calls, 0x0086BC10; it only records the call here.
static int g_calls = 0;
static const void* g_maps[8];
static bool g_right = true;
void CRandomAppearanceMorph::AddTextureToTextureMorph(TTextureMorphMap& texture_morphs, long original_texture, const CTextureMorph& morph)
{
    g_maps[g_calls++] = &texture_morphs;
    if (original_texture != 11 || morph.NewTexture != 22) g_right = false;
}

int main()
{
    CRandomAppearanceMorph random;
    CRandomAppearanceMorph::TTextureMorphMap maps[3];
    random.BodyPartTextureMorphs._M_start = maps;
    random.BodyPartTextureMorphs._M_finish = maps + 3;
    random.MaxTextureGroupID = 4;
    random.AddTextureMorphToBodyPart(2, 11, 22, 7);
    if (g_calls != 1 || g_maps[0] != maps + 2 || !g_right || random.MaxTextureGroupID != 7) { printf("FAIL higher group\n"); return 1; }
    random.AddTextureMorphToBodyPart(0, 11, 22, 6);
    if (g_calls != 2 || g_maps[1] != maps || !g_right || random.MaxTextureGroupID != 7) { printf("FAIL lower group\n"); return 1; }
    random.AddTextureMorphToBodyPart(1, 11, 22, 0x80000000);
    if (g_calls != 3 || g_maps[2] != maps + 1 || random.MaxTextureGroupID != 0x80000000) { printf("FAIL unsigned\n"); return 1; }
    printf("0086bcc0_TEST PASS\n");
    return 0;
}
