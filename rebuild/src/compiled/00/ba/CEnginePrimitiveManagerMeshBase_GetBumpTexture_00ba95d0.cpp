// CEnginePrimitiveManagerMeshBase::GetBumpTexture(const C3DMeshMaterial* material, CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >* surfaces, unsigned long mipmap_level, bool& failed, const CGraphicDataBank* graphic_bank, const bool block_on_load) -- the texture of a material's bump map frame at the wanted mipmap: the bank's blank bump texture when the material has no bump map, a composed surface texture when the composite surface map yields one, else the per-frame GetFrame body of CGraphicInfoFrame (touch the resource LRU, begin loading, force the load when the renderer blocks on loads or `force` is set) returning the frame's texture, or the frame's blank texture while it is still loading
// Leaf: ?GetBumpTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@KAA_NPBVCGraphicDataBank@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA95D0, 597 bytes, static __fastcall (material ecx, surfaces edx; mipmap_level, failed, graphic_bank,
//   block_on_load on the stack; `ret 10h`); `failed` is not read. Speed TU (no pragma).
// Identity (proven): Ego_r.pdb / FableWin.pdb ?GetBumpTexture@CEnginePrimitiveManagerMeshBase@@SIPBVCTexture@@PBVC3DMeshMaterial@@PAV?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@KAA_NPBVCGraphicDataBank@@_N@Z
//   (Ego_r donor order GetDiffuseTexture 00a5fff0 / GetBumpTexture 00a60220 / GetReflectionTexture 00a60440 / Get2DAlphaMaskTexture
//   00a60640 = retail 0x00BA9360 / 0x00BA95D0 / 0x00BA9830 / 0x00BA9A70); the body reads C3DMeshMaterial::BumpMapBankIndex (+0x14)
//   and passes `bump = true` to GetComposedTexture; the six callers 0x00BA495F.. 0x00BD4A91 are the mesh renderers. Catalog
//   "_global::GetBumpTexture" is right but for the class.
// Callees: CGraphicDataBank::GetBlankTexture(ETextureType) 0x009FD150 (TEXTURE_TYPE_BUMP), CEnginePrimitiveManagerMeshBase::GetComposedTexture
//   0x00BEBED0 (private static __fastcall: long& index, surfaces, mipmap, bump, bank), CResource::ListRemove 0x009FBFB0 / ListInsert
//   0x009FBF90, CFrameData::BeginLoading 0x009FDE80, CFrameData::CFrameData(const CGraphicInfoFrame*) 0x009FE380 (operator new
//   0x00BFEA1A, 0x44 bytes), CGraphicInfoFrame::InternalGetFrameForcedLoading 0x009FF6B0, CGraphicInfoFrame::GetBlankTexture
//   0x009FD3F0; NEngineInternal::GPPrimitiveRenderer 0x01436E80 (inline GetBlockOnLoad, +4).
// Shape: shared headers with the opt-ins of the landed sibling GetReflectionTexture 0x00BA9830; the flags are 0x11 here, and the composed texture goes first.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETBANK_DIRECT
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING
#define FABLE_RETAIL_CFRAMEDATA_ISLOADING_ISNULL
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CRESOURCEBANK_CURRENTFRAME_DIRECT
#define FABLE_RETAIL_CMANAGEDTEXTURE_TOUCHTEXTURE_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CASTTOBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ANIMATEDMESH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINECOMPONENT
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicInfoFrame.h"
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

const CTexture* CEnginePrimitiveManagerMeshBase::GetBumpTexture(const C3DMeshMaterial* material, CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >* surfaces, unsigned long mipmap_level, bool& failed, const CGraphicDataBank* graphic_bank, const bool block_on_load)
{
    const CTexture* texture;
    long graphic_index = material->GetBumpMapBankIndex();
    if (graphic_index == 0)
        return graphic_bank->GetBlankTexture(CGraphicDataBank::TEXTURE_TYPE_BUMP);
    if (surfaces) {
        const CTexture* composed = GetComposedTexture(graphic_index, *surfaces, mipmap_level, true, graphic_bank);
        if (composed)
            return composed;
    }
    const CGraphicInfoFrame* frame_info = graphic_bank->PeekGraphicInfoFrame(graphic_index, 0);
    unsigned long get_flags = 0;
    if (NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad() || block_on_load)
        get_flags = 0x11;
    if (frame_info->GetTexture(&texture, mipmap_level, get_flags))
        return texture;
    return frame_info->GetBlankTexture();
}
