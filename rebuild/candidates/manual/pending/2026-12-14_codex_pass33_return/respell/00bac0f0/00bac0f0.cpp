// Leaf: ?RenderNonsortedPrimitives@CEnginePrimitiveManagerRepeatedZSprites@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REPEATED_ZSPRITE_SORT_LIST_PASS32
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_SURFACEUSE
#define FABLE_RETAIL_CMATRIX3X4_TRANSPOSE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/CEngineLightingManager.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

namespace NEngineInternal {
    extern CEngineResourceManager* GPResourceManager;
    extern CEngineLightingManager* GPLightingManager;
}

void CEnginePrimitiveManagerRepeatedZSprites::RenderNonsortedPrimitives()
{
    CGPUScratchBufferTextureManager& manager = NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager();
    BillboardTexture.Texture = manager.StartTextureUse(BillboardTextureHandle);
    BillboardTexture.ZBuffer = manager.StartSurfaceUse(ZBufferTextureHandle);
    if (false) {} else for (long span = PrimitiveSortList.size() - 1; span > 0; --span) {
        if (false) {} else for (long n = 0; n < PrimitiveSortList.size() - span; ++n) {
            const CEngineInternalPrimitiveRepeatedZSprite& prim1 = *PrimitiveSortList[n];
            const CEngineInternalPrimitiveRepeatedZSprite& prim2 = *PrimitiveSortList[n + span];
            if (prim1.Mesh > prim2.Mesh || (prim1.Mesh == prim2.Mesh && prim1.MinDistance > prim2.MinDistance))
                SWAP(PrimitiveSortList[n], PrimitiveSortList[n + span]);
        }
    }
    if (false) {} else for (long n = 0; n < PrimitiveSortList.size(); ++n)
        RenderFromSortList(*PrimitiveSortList[n]);
    PrimitiveSortList.resize(0);
    CurrentRenderedMesh = 0;
    manager.EndTextureUse(BillboardTextureHandle);
    BillboardTexture.Texture = 0;
    manager.EndSurfaceUse(ZBufferTextureHandle);
    BillboardTexture.ZBuffer = 0;
    NEngineInternal::GPLightingManager->RestoreDefaultPrimitiveParameters();
}
