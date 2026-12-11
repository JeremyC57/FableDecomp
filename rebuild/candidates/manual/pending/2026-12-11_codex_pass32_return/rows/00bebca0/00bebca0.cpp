// Leaf: ?PreloadReflectionTexture@CEnginePrimitiveManagerMeshBase@@SIXPBVC3DMeshMaterial@@KAA_NPBVCGraphicDataBank@@@Z
// Flags: /O2 /Oy /W3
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
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ACCEPTABLEPRELOADMIPMAP
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP
#include "engine/CEnginePrimitiveManagerMeshBase.h"

#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicInfo.h"

void FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::PreloadReflectionTexture(
    const C3DMeshMaterial* material, unsigned long mipmap_level, bool& failed,
    const CGraphicDataBank* graphic_bank)
{
    long graphic_index = material->GetReflectionMapBankIndex();
    if (graphic_index) {
        const CGraphicInfoFrame* frame_info = graphic_bank->PeekGraphicInfoFrame(graphic_index, 0);
        if (frame_info) {
            unsigned long acceptable_mipmap = GetAcceptablePreloadMipmap(mipmap_level, frame_info);
            const CTexture* texture;
            if (!frame_info->GetTexture(&texture, mipmap_level, 0) ||
                (unsigned long)frame_info->GetCurrentLoadedMipmapLevel() > acceptable_mipmap)
                failed = true;
        }
    }
}
