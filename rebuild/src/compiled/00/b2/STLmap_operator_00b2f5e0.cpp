// std::map::operator[](const pair<long, long>& k) -- STLport subscript of CEngineSurfaceCompositionManager's map<pair<long, long>, CEngineTextureMorph>: lower_bound, insert (k, CEngineTextureMorph()) when absent, return the morph record
// Leaf: ??A?$map@U?$pair@JJ@std@@VCEngineTextureMorph@@U?$less@U?$pair@JJ@std@@@2@V?$allocator@U?$pair@$$CBU?$pair@JJ@std@@VCEngineTextureMorph@@@std@@@2@@std@@QAEAAVCEngineTextureMorph@@ABU?$pair@JJ@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2F5E0, 171 bytes, __fastcall `ret 4`.
// Identity: Ego_r.pdb CEngineSurfaceCompositionManager::GeneratedMorphs (+0xB38) is map<pair<long, long>,
//   CEngineTextureMorph>; only caller CEngineSurfaceCompositionManager::UpdateDiskCacheTexture (0x00B2D921). In TLC the
//   record is 20 bytes: OriginalTextureIndex +0, MorphID +4, vector<CCompositeBlendDesc> Blends +8 (12-byte STLport
//   vector of the 16-byte blend descs; the PDB's 24 bytes are a later 16-byte vector). The manifest type agrees.
// Callees: _M_lower_bound @ 0x00B2E830 (node pointer in eax), vector<CCompositeBlendDesc> copy ctor @ 0x005BB346 (a
//   size-TU COMDAT), _Rb_tree::insert_unique(iterator, const value_type&) @ 0x00B2F240 (result through the dead `k`
//   slot), free @ 0x00BFEA14.
// Shape: STLport 4.6 map::operator[] with the pair key's STLport operator< inline (`jg`/`jl` on first, `jge` on second);
//   the default record (two zero longs, empty vector) is copied memberwise into the value_type temporary (the longs fold
//   to zero stores, the vector through its copy ctor); the value_type's ~vector frees the null-tested start.
//   The vector copy constructor is visible and called: VC7.1 sees that it only reads its argument and folds the default record's
//   ~vector away. Default constructor: two zeros (FableWin ??0CEngineTextureMorph@@QAE@XZ 0x02D87870).
// Inline-budget: noinline on the blend vector copy (_STLP_BLEND_VECTOR_COPY_CALLED) -- retail calls 0x005BB346 here; without it the visible size body is expanded and the bytes differ.
#define FABLE_RETAIL_ENGINE_MORPH_EXTERNAL_ELEMENT_PASS33
#define FABLE_RETAIL_CENGINETEXTUREMORPH_COPY_SIZE_BODY   // the copy of 0x005BB9FA is size code
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED   // the copy of the default record calls 0x005BB346
#define FABLE_RETAIL_STLP_DECAL_HEAP   // pair operator<
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE   // _M_lower_bound 0x00B2E830 is called
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CEngineTextureMorph.h"
#include "stlport/fable_map.h"
inline CEngineTextureMorph::CEngineTextureMorph() : OriginalTextureIndex(0), MorphID(0) { }
template CEngineTextureMorph& std::map<std::pair<long, long>, CEngineTextureMorph>::operator[](const std::pair<long, long>&);
