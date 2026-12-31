// CEngineInternalPrimitiveMorphInfo::InitialiseHiddenMaterials(const C3DMesh2& mesh) -- size the per-material hidden flags to the mesh's material count and set each flag when the material's name is in HiddenMaterialNames
// Leaf: ?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEC8D0, 127 bytes, `__fastcall`, `ret 4`. Ego_r.pdb:
// ?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z (the manifest label
// "CEngineInternalPrimitive_UpdateVisibilityVector" is descriptive). Callers: nine render paths (static/animated/2D managers).
// Callees: vector<unsigned char>::resize(n, const unsigned char&) @ 0x00486189, the set's
// out-of-line _M_find @ 0x004B9370 (returns the node; compared with the header = end()).
// Layout (Ego_r.pdb CEngineInternalPrimitiveMorphInfo, retail sizes: CVectorMap 0x10, STLport set 0xc, STLport vector 0xc): TextureDecals
// +0, CompositeSurfaces +0x10, HiddenMaterialNames set<CCharString> +0x20, HiddenMaterials vector<unsigned char> +0x2c.
// C3DMesh2 (Ego_r.pdb names, retail offsets 8 below the PDB's): MaterialCount +0x88, Materials +0x8c; C3DMeshMaterial is 0x30
// bytes with its CCharString Name at +8.
// Shape: the count is read once into a local (ebp: the loop limit and the resize argument), the resize's `false` value is a byte
// temporary in the frame; per material the flag is a bool local cleared before the find (`xor bl,bl`) and set on a hit, stored
// through the re-read vector start; the &set and &HiddenMaterials pointers live in frame words (register pressure). The count
// in ebp and &set in a frame word need the body of the out-of-line _M_find visible (stlport/fable_map.h, the text of 0x004B9370);
// declared only, VC7.1 swaps them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY    // 0x0042AAB3
// Inline-budget: FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (shared header) -- CCharString::operator< expanded in less<CCharString>, as in 0x0042AAB3;
// without it the unused copy of 0x0042AAB3 is wrong, the row itself does not change.
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY // 0x00486189
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

class C3DMeshMaterial {                            // 0x30 bytes
public:
    void*         __vftable;                       // +0x00
    long          MaterialIndex;                   // +0x04
    CCharString   Name;                            // +0x08
    unsigned char _pad0c[0x24];
};

class C3DMesh2 {
public:
    unsigned char    _pad00[0x88];
    unsigned long    MaterialCount;                // +0x88
    C3DMeshMaterial* Materials;                    // +0x8c
};

class CEngineInternalPrimitiveMorphInfo {
public:
    unsigned char TextureDecals[0x10];             // +0x00 CVectorMap<pair<long,long>, CEngineTextureDecal>
    unsigned char CompositeSurfaces[0x10];         // +0x10 CVectorMap<long, CCompositeSurfaceInfo>
    typedef std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> > HiddenMaterialSet;
    HiddenMaterialSet HiddenMaterialNames;         // +0x20
    std::vector<unsigned char> HiddenMaterials;         // +0x2c
    void InitialiseHiddenMaterials(const C3DMesh2& mesh);
};

void CEngineInternalPrimitiveMorphInfo::InitialiseHiddenMaterials(const C3DMesh2& mesh)
{
    unsigned long count = mesh.MaterialCount;
    HiddenMaterials.resize(count, false);
    for (unsigned long i = 0; i < count; ++i) {
        bool hidden = false;
        HiddenMaterialSet::iterator it = HiddenMaterialNames.find(mesh.Materials[i].Name);
        if (it != HiddenMaterialNames.end())
            hidden = true;
        HiddenMaterials[i] = hidden;
    }
}