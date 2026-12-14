// CEnginePrimitiveManagerRepeatedZSprites::RenderNonsortedPrimitives() -- lock the billboard and z-buffer scratch textures, order the sort list (gap pass: by mesh, then by depth), render every entry, empty the list, release the textures and flush the lighting manager's pending fog/colour state
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAC0F0, length 560 bytes (body 0x229 + int3 padding), plain `ret`.
// Callees: CGPUScratchBufferTextureManager::StartSurfaceUse 0x00F36EE0 / 0x00F36F10 and the matching ends 0x00F36F00 / 0x00F36F30
//   on g_pDisplayManager(0x01436E98)+0x3190, RenderFromSortList 0x00BAA870, memmove 0x00BFEAE6, vector _M_fill_insert 0x00BAC800.
// Layout: local model -- the retail sort list is a 12-byte STLport vector (the PDB CArray is 0x10), so every later member sits 4
//   bytes lower than engine/CEnginePrimitiveManagerRepeatedZSprites.h (BillboardTextureHandle +0xa4, ZBufferTextureHandle +0xa8,
//   ControlPointWeightingPower/count +0xc0).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Lighting: the shared engine/CEngineLightingManager.h (retail branch); the closing reset is its inline
//   ?RestoreDefaultPrimitiveParameters@CEngineLightingManager@@QAEXXZ (faded-shadow off, default theme channel, self-illumination 0).
//   NF44 (round 6): the 0x01436E98 global is NEngineInternal::GPResourceManager and its +0x3190 member the CGPUScratchBufferTextureManager
//   (engine/CEngineResourceManager.h, engine/CGPUScratchBufferTextureManager.h, Ego_r.pdb spellings): 0x00F36EE0 / 0x00F36F00 are
//   StartTextureUse / EndTextureUse (the entry's texture +4) and 0x00F36F10 / 0x00F36F30 StartSurfaceUse / EndSurfaceUse (+8); were the
//   CDisplayManagerView / g_pDisplayManager stand-ins with StartSurfaceUse / StartSurfaceUse2 / EndSurfaceUse / EndSurfaceUse2.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00bac0f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
