// CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(const C3DMeshMaterial* material, CEngineInternalPrimitiveMorphInfo* morph_info,
// unsigned long mipmap, bool& preloading, const CGraphicDataBank* graphic_bank) -- when the material has a bump map and it is not served
// by a composed surface, fetch its bank frame's texture at the mipmap (starting the load when needed) and set `preloading` when the
// texture is not there yet or is loaded coarser than the acceptable preload mipmap
// Leaf: ?PreloadBumpTexture@CEnginePrimitiveManagerMeshBase@@SIXPBVC3DMeshMaterial@@PAVCEngineInternalPrimitiveMorphInfo@@KAA_NPBVCGraphicDataBank@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BEC470, 526 bytes, public static __fastcall (material ecx, morph_info edx; `ret 0Ch`).
// Identity: Ego_r.pdb 0x00AA4690 / FableWin.pdb 0x02EE4AE0 (same spelling). The statement order is FableWin's (debug 0x02EE4AE0:
//   GetBumpMapBankIndex, GetComposedTexture, PeekGraphicInfoFrame, GetAcceptablePreloadMipmap, GetTexture, GetCurrentLoadedMipmapLevel).
// Callees: GetComposedTexture 0x00BEBED0 (CompositeSurfaces +0x10, is_bump true), GetAcceptablePreloadMipmap 0x00BEBBE0; inline
//   CGraphicDataBank::PeekGraphicInfoFrame, CGraphicInfoFrame::GetTexture (TouchFrame: CResource::ListRemove 0x009FBFB0 / ListInsert
//   0x009FBF90; CFrameData::BeginLoading 0x009FDE80; operator new 0x00BFEA1A + CFrameData(const CGraphicInfoFrame*) 0x009FE380) and
//   GetCurrentLoadedMipmapLevel.
// Inferred: parameter and local names (FableWin.pdb records none for this function's locals in the dumps read; the parameter names
//   follow the CEnginePrimitiveManagerMeshBase.h declarations of the sibling getters).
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
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/CEngineInternalPrimitiveMorphInfo.h"
#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicInfo.h"

void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(const C3DMeshMaterial* material,
    CEngineInternalPrimitiveMorphInfo* morph_info, unsigned long mipmap, bool& preloading, const CGraphicDataBank* graphic_bank)
{
    long bump_index = material->GetBumpMapBankIndex();
    if (bump_index)
    {
        if (morph_info && GetComposedTexture(bump_index, morph_info->CompositeSurfaces, mipmap, true, graphic_bank))
            return;
        const CGraphicInfoFrame* frame = graphic_bank->PeekGraphicInfoFrame(bump_index, 0);
        if (frame)
        {
            unsigned long acceptable_mipmap = GetAcceptablePreloadMipmap(mipmap, frame);
            const CTexture* texture;
            if (!frame->GetTexture(&texture, mipmap, 0) || (unsigned long)frame->GetCurrentLoadedMipmapLevel() > acceptable_mipmap)
                preloading = true;
        }
    }
}
