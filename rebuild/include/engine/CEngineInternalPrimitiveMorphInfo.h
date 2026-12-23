#ifndef FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHINFO_H
#define FABLE_ENGINE_CENGINEINTERNALPRIMITIVEMORPHINFO_H
#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Both original PDB class/field/method records; native parent00BA1140 uses these original owners.
#include "engine/CVectorMap.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CCompositeSurfaceInfo.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
class C3DMesh2;
class CEngineInternalPrimitiveMorphInfo {
public:
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_CTOR_DECL
 CEngineInternalPrimitiveMorphInfo();                                    // 0x00BAA250 (opt-in, rows 0x00BD9710, 0x00BD9940): landed, called out of line
#endif
#ifdef FABLE_RETAIL_ENGINE_MORPH_INFO_DESTRUCTION
 ~CEngineInternalPrimitiveMorphInfo();
#endif
 const unsigned char* GetHiddenMaterials(const C3DMesh2&);
 // Both original PDB signatures and native00BA1490 call00BEC8D0; existing binding agrees.
 void InitialiseHiddenMaterials(const C3DMesh2&);
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_DECALS_PASS26
 // Both original PDBs; original02ee4700 and native00becde0 are the same three-phase rebuild.
 void InitialiseTextureDecals(const std::vector<CEngineTextureDecal>& texture_decals);
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES
 // B3 opt-in (row 0x00BECBA0): Ego_r.pdb 0x00AA4D20 / FableWin.pdb 0x02EE4220
 // ?InitialiseCompositeSurfaces@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@@Z.
 // Declaration only. Needs engine/CEngineTextureMorph.h.
 void InitialiseCompositeSurfaces(const std::vector<CEngineTextureMorph>& texture_morphs);
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_SETHIDDENMATERIALS
 // Opt-in (row 0x00BEBE90 and its callers, the Update functions of the morphed meshes): Ego_r.pdb 0x00AA4CD0 / FableWin.pdb 0x02EE4090
 // ?SetHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@@Z.
 // A declaration only: no layout change.
 void SetHiddenMaterials(const std::set<CCharString>& hidden_material_names);   // 0x00BEBE90
#endif
 CVectorMap<std::pair<long,long>,CEngineTextureDecal> TextureDecals;
 CVectorMap<long,CCompositeSurfaceInfo> CompositeSurfaces;
 std::set<CCharString> HiddenMaterialNames;
 CArray<unsigned char> HiddenMaterials;
};
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_DECALS_PASS26
FABLE_STATIC_ASSERT_AT(29, sizeof(CEngineInternalPrimitiveMorphInfo)==0x38);
#endif
#else
// CEngineInternalPrimitiveMorphInfo (Ego_r.pdb / FableWin.pdb), moved out of agentC22's engine/CEngineInternalPrimitiveMorphedStaticMesh.h
// unchanged (wfA6b) so the morphed animated-mesh headers can share it without pulling CEngineInternalPrimitiveStaticMesh.h (its
// CEngineRenderInfoStaticMesh.h redefines CEngineRenderInfoMeshBase, which clashes with CEngineRenderInfoMeshBase.h in one TU).
// Layout notes: see that header (retail sizeof 0x38: TextureDecals +0x00, CompositeSurfaces +0x10, names +0x20, array +0x2C).
#include "rebuild_abi.h"
#include "engine/CVectorMap.h"
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL
#include "engine/CEngineTextureDecal.h"
#include "fable_compiler.h"
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_HIDDENMATERIALS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "fable_compiler.h"
class C3DMesh2;
#endif
class CEngineTextureDecal;
class CCompositeSurfaceInfo;
class CEngineInternalPrimitiveMorphInfo {
public:
    CVectorMap<std::pair<long,long>,CEngineTextureDecal,CKeyPairCompareLess<std::pair<long,long>,CEngineTextureDecal> > TextureDecals;   // +0x00
    CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<long,CCompositeSurfaceInfo> > CompositeSurfaces;                       // +0x10
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_HIDDENMATERIALS
    // Retail opt-in (wfA6b, row 0x00BA6240 CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitiveToShadowBuffer): the two members
    // typed (Ego_r.pdb names: set<CCharString> HiddenMaterialNames, CArray<unsigned char> HiddenMaterials; retail offsets +0x20 / +0x2C)
    // and FableWin.pdb ?GetHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEPBEABVC3DMesh2@@@Z (0x02E82240, 28i/76b; no retail
    // out-of-line copy, so FABLE_FORCEINLINE (plain inline is called in that caller); expanded at 0x00BA6518..0x00BA654C: no names -> 0, an empty array is built by
    // ?InitialiseHiddenMaterials@CEngineInternalPrimitiveMorphInfo@@QAEXABVC3DMesh2@@@Z 0x00BEC8D0, then the array's GetAsCArray).
    std::set<CCharString> HiddenMaterialNames;                           // +0x20
    CArray<unsigned char> HiddenMaterials;                               // +0x2c
    void InitialiseHiddenMaterials(const C3DMesh2& mesh);                // 0x00BEC8D0
    FABLE_FORCEINLINE const unsigned char* GetHiddenMaterials(const C3DMesh2& mesh)
    {
        if (HiddenMaterialNames.empty())
            return 0;
        if (HiddenMaterials.empty())
            InitialiseHiddenMaterials(mesh);
        return HiddenMaterials.GetAsCArray();
    }
#else
    unsigned char _opaque_0x20[0x18];                                    // +0x20 HiddenMaterialNames (set), HiddenMaterials (CArray)
#endif
#ifdef FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL
    // Opt-in (agent FIX2, row 0x00BEC000 PreloadDiffuseTexture): FableWin.pdb 0x02E80B10
    // ?GetTextureDecal@CEngineInternalPrimitiveMorphInfo@@QAEPAVCEngineTextureDecal@@JJ@Z, expanded in retail at 0x00BEC02A..0x00BEC06C (the
    // (original texture, decal id) key pair in the frame, the out-of-line LowerBound 0x00BD8480, the pair compare, &it->second or 0); the
    // out-of-line copy is 0x00BD8800. The including row includes engine/CEngineTextureDecal.h and fable_compiler.h first.
    // Inline-budget: FABLE_FORCEINLINE; a plain inline is called out of line in PreloadDiffuseTexture (DIFFER 1075v1124).
    FABLE_FORCEINLINE CEngineTextureDecal* GetTextureDecal(long original_texture, long decal_id)
    {
        CVectorMap<std::pair<long,long>,CEngineTextureDecal,CKeyPairCompareLess<std::pair<long,long>,CEngineTextureDecal> >::iterator it =
            TextureDecals.Find(std::pair<long,long>(original_texture, decal_id));
        return it != TextureDecals.end() ? &it->second : 0;
    }
#endif
};
#endif
#endif
