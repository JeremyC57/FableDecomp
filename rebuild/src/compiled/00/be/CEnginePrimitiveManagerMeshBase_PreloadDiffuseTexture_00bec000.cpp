// CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(const C3DMeshMaterial* material, CEngineInternalPrimitiveMorphInfo* morph_info,
// unsigned long mipmap, bool& preloading, const CGraphicDataBank* graphic_bank) -- when the material has a diffuse map: with morph info,
// preload every overlaid blend texture of the material's texture decal (setting `preloading` for each one not yet loaded fine enough),
// then stop if a composed surface serves the map; otherwise preload the diffuse map's own bank frame the same way
// Leaf: ?PreloadDiffuseTexture@CEnginePrimitiveManagerMeshBase@@SIXPBVC3DMeshMaterial@@PAVCEngineInternalPrimitiveMorphInfo@@KAA_NPBVCGraphicDataBank@@@Z
// Flags: none
// Inline-budget: CEngineInternalPrimitiveMorphInfo::GetTextureDecal is FABLE_FORCEINLINE in its header opt-in (a plain inline is called,
//   DIFFER(1075v1124)); retail expands it at 0x00BEC02A..0x00BEC06C.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEC000, 1124 bytes, public static __fastcall (material ecx, morph_info edx; `ret 0Ch`).
// Identity: Ego_r.pdb 0x00AA4270 / FableWin.pdb 0x02EE4900 (same spelling). Statement order: FableWin debug 0x02EE4900 (GetDiffuseMapBankIndex;
//   GetTextureDecal(GetDiffuseMapBankIndex(), GetDecalID()); the blend loop over OverlaidBlends.size() with PeekGraphicInfoFrame /
//   GetAcceptablePreloadMipmap / GetTexture / GetCurrentLoadedMipmapLevel; GetComposedTexture; then the map's own frame).
// Callees: CVectorMap<pair<long,long>, CEngineTextureDecal>::LowerBound 0x00BD8480 (GetTextureDecal expanded), GetComposedTexture
//   0x00BEBED0 (is_bump false), GetAcceptablePreloadMipmap 0x00BEBBE0 (twice); inline PeekGraphicInfoFrame, GetTexture (twice: TouchFrame's
//   ListRemove 0x009FBFB0 / ListInsert 0x009FBF90, BeginLoading 0x009FDE80, operator new 0x00BFEA1A + CFrameData ctor 0x009FE380),
//   GetCurrentLoadedMipmapLevel.
// Inferred: the blend loop's test is spelled `!(GetTexture(..) && level <= acceptable)`, as the debug body's materialised bool (0x02EE49E6)
//   reads; the second frame's test `!GetTexture(..) || level > acceptable` as its branch chain (0x02EE4A5C). Local names descriptive.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ACCEPTABLEPRELOADMIPMAP
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_GETTEXTUREDECAL
#define FABLE_RETAIL_C3DMESHMATERIAL_DECALID
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicInfo.h"

void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(const C3DMeshMaterial* material,
    CEngineInternalPrimitiveMorphInfo* morph_info, unsigned long mipmap, bool& preloading, const CGraphicDataBank* graphic_bank)
{
    long diffuse_index = material->GetDiffuseMapBankIndex();
    if (diffuse_index)
    {
        if (morph_info)
        {
            CEngineTextureDecal* decal = morph_info->GetTextureDecal(material->GetDiffuseMapBankIndex(), material->GetDecalID());
            if (decal)
            {
                long num_blends = decal->OverlaidBlends.size();
                for (long i = 0; i < num_blends; ++i)
                {
                    const CGraphicInfoFrame* frame = graphic_bank->PeekGraphicInfoFrame(decal->OverlaidBlends[i].TextureIndex, 0);
                    if (frame)
                    {
                        unsigned long acceptable_mipmap = GetAcceptablePreloadMipmap(mipmap, frame);
                        const CTexture* texture;
                        if (!(frame->GetTexture(&texture, mipmap, 0) && (unsigned long)frame->GetCurrentLoadedMipmapLevel() <= acceptable_mipmap))
                            preloading = true;
                    }
                }
            }
            if (GetComposedTexture(diffuse_index, morph_info->CompositeSurfaces, mipmap, false, graphic_bank))
                return;
        }
        const CGraphicInfoFrame* frame = graphic_bank->PeekGraphicInfoFrame(diffuse_index, 0);
        if (frame)
        {
            unsigned long acceptable_mipmap = GetAcceptablePreloadMipmap(mipmap, frame);
            const CTexture* texture;
            if (!frame->GetTexture(&texture, mipmap, 0) || (unsigned long)frame->GetCurrentLoadedMipmapLevel() > acceptable_mipmap)
                preloading = true;
        }
    }
}
