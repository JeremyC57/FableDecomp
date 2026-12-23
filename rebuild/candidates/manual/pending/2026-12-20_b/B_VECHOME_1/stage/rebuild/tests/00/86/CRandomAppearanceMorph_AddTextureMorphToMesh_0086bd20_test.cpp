// Behaviour test for 0x0086BD20 CRandomAppearanceMorph::AddTextureMorphToMesh(mesh_index, original_texture, new_texture, group_id): one morph for every mesh with that index
// in the three body parts; the highest group id is kept.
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
    CArray<CRandomAppearanceMorph::CBodyPartMesh> parts[3];
    CRandomAppearanceMorph::CBodyPartMesh meshes[6];
    static const long index[6] = { 3, 5, 3, 3, 8, 3 };
    int i;
    for (i = 0; i < 6; ++i) meshes[i].MeshIndex = index[i];
    parts[0]._M_start = meshes;     parts[0]._M_finish = meshes + 3;
    parts[1]._M_start = parts[1]._M_finish = 0;
    parts[2]._M_start = meshes + 3; parts[2]._M_finish = meshes + 6;
    random.BodyParts._M_start = parts;
    random.BodyParts._M_finish = parts + 3;
    random.MaxTextureGroupID = 4;
    random.AddTextureMorphToMesh(3, 11, 22, 7);
    if (g_calls != 4 || !g_right || random.MaxTextureGroupID != 7) { printf("FAIL four meshes\n"); return 1; }
    if (g_maps[0] != &meshes[0].TextureMorphs || g_maps[1] != &meshes[2].TextureMorphs || g_maps[2] != &meshes[3].TextureMorphs || g_maps[3] != &meshes[5].TextureMorphs) { printf("FAIL maps\n"); return 1; }
    random.AddTextureMorphToMesh(9, 11, 22, 6);
    if (g_calls != 4 || random.MaxTextureGroupID != 7) { printf("FAIL no mesh\n"); return 1; }
    printf("0086bd20_TEST PASS\n");
    return 0;
}
