// CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces(const vector<CEngineTextureMorph>& texture_morphs) -- rebuild the
// original-texture -> composite surface map: for each morph reuse the surface already keyed by its original texture (or have the
// surface composition manager add one), set the morph as its current one, collect the pairs into a new map, sort it and swap it in
// (the old pairs are released by the temporary's destructor)
// Leaf: ?InitialiseCompositeSurfaces@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BECBA0, length 567 bytes (`ret 4`).
// Identity: Ego_r.pdb 0x00AA4D20 / FableWin.pdb 0x02EE4220 (same spelling; Engine_Primitive_Manager_Mesh_Base.obj in both). The
//   landed `?InitialiseCompositeSurfaces@...@@QAEXABUCDescVector@@@Z` row-local spelling is withdrawn (B3, 2026-12-20).
// Callees: vector<pair<long, CCompositeSurfaceInfo> >::reserve 0x00BEEB80, CBaseClass ctor / dtor 0x0099A2D0 / 0x0099A2E0,
//   CVectorMap<long, CCompositeSurfaceInfo>::LowerBound 0x00BED2A0 (Find expanded), CEngineSurfaceCompositionManager::AddSurface
//   0x00B2C460 on NEngineInternal::GPSurfaceCompositionManager 0x01436EAC (Ego_d.pdb public; the 0x00BEBED0 row's declaration),
//   vector<CCompositeBlendDesc>::operator= 0x006CADE0, _M_insert_overflow 0x00BEEF90, sort 0x00BEF5C0 (__fastcall),
//   __destroy_aux 0x00BA9FD0 (__fastcall), free 0x00BFEA14.
// Body (FableWin.pdb 0x02EE4220, /Od, calls in order): size, the CVectorMap ctor, reserve, operator[], the CCompositeSurfaceInfo ctor,
//   Find / end / !=, CCompositeSurfaceInfo::operator=, AddSurface, CCompositeSurfaceInfo::SetCurrentMorph, CVectorMap::Insert, the info
//   dtor, Update, CVectorMap::swap, the map dtor. Ego_d.pdb lists the CCompositeSurfaceInfo default ctor and SetCurrentMorph as user
//   members (the copy ctor, operator= and dtor compiler-generated).
// Shape: reserve / _M_insert_overflow / __uninitialized_copy / __uninitialized_fill_n bodies visible, kept out of line (the STLport
//   _vector.c pattern): VC7.1 then keeps the new map's finish in edi across the loop (0x00BECBE3 `mov edi,[esp+28h]`); with any of
//   them declared only the leaf differs (615v569). The emitted copies of reserve, _M_insert_overflow, LowerBound,
//   __uninitialized_copy (both const and non-const source) and __uninitialized_fill_n equal retail 0x00BEEB80 / 0x00BEEF90 /
//   0x00BED2A0 / 0x00BEDB60 / 0x00BEDBB0. vector<CCompositeBlendDesc>::operator= is called (its body would emit a copy that is not
//   retail's 0x006CADE0 shape in this TU), so it is declared as the explicit specialization, as the landed 0x005BFB96 row does for
//   vector<long>; the leaf is the same with or without its body.
// Unit: the CCompositeSurfaceInfo default ctor home 0x00BED440 is this unit's thin row (Option S): FableWin.pdb emits that ctor in
//   this object right after this function (interleaved at first use), Ego_r.pdb has no out-of-line copy (header-inline), and retail
//   0x00BED440 sits between this object's template COMDATs 0x00BED2A0 and 0x00BED640.
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDSURFACE
#define FABLE_RETAIL_CCOMPOSITESURFACEINFO_SETCURRENTMORPH
#define FABLE_RETAIL_CCOMPOSITESURFACECACHE_SETCURRENTMORPH
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SWAP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
#define FABLE_RETAIL_CCOMPOSITESURFACEINFO_INLINE_CTOR
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CEngineTextureMorph.h"
namespace std { template<> vector<CCompositeBlendDesc>& vector<CCompositeBlendDesc>::operator=(const vector<CCompositeBlendDesc>&); }   // 0x006CADE0
#include "engine/CCompositeSurfaceInfo.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
namespace NEngineInternal { extern CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }   // 0x01436EAC

void CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces(const std::vector<CEngineTextureMorph>& texture_morphs)
{
    unsigned long size = texture_morphs.size();
    CVectorMap<long, CCompositeSurfaceInfo> new_composite_surfaces;
    new_composite_surfaces.reserve(size);
    for (unsigned long c1 = 0; c1 < size; ++c1) {
        const CEngineTextureMorph& morph = texture_morphs[c1];
        CCompositeSurfaceInfo info;
        CVectorMap<long, CCompositeSurfaceInfo>::iterator it = CompositeSurfaces.Find(morph.OriginalTextureIndex);
        if (it != CompositeSurfaces.end())
            info = it->second;
        else
            NEngineInternal::GPSurfaceCompositionManager->AddSurface(info);
        info.SetCurrentMorph(morph);
        new_composite_surfaces.Insert(morph.OriginalTextureIndex, info);
    }
    new_composite_surfaces.Update();
    CompositeSurfaces.swap(new_composite_surfaces);
}
