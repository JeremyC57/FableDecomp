// Row 0x00BF4130 CEngineLandscapePatch::LoadTextures (retail leaf ?LoadTextures@CEngineLandscapePatch@@AAE_NM@Z, private; Ego_r.pdb and
// FableWin.pdb; FableWin 0x02DF95A0, locals this, distance_from_camera_squared, n, frame).
// Leaf: ?LoadTextures@CEngineLandscapePatch@@AAE_NM@Z
// CEngineLandscapePatch has no shared header outside _quarantine/, so under ruling RN-FIX1-1 option (a) it is modelled here with the Ego_r
// layout (ghidra_out/struct_layouts_egor.tsv, sizeof 72), as the landed sibling row 0x00BF3A90 LoadHeader does.
// Body in FableWin statement order: while the textures are not yet known loaded, set TexturesLoaded and clear it again for any fast-access
// terrain texture whose frame is not loaded (CEngineResourceManager::GetTerrainTexture and CGraphicInfoFrame::IsLoaded, both inline in
// retail at 0x00BF4160..0x00BF41D6); then report the ids to CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed 0x00B67EC0.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_ADDFRAMEFOREGROUNDTEXTURESUSED
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAIN_ACCESSORS_PASS30
#define FABLE_RETAIL_CGRAPHICINFOFRAME_ISLOADED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_BEGINLOADING
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/C3DBoundingBox.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineResourceManager.h"
#include "engine/NEngineInternal.h"
#include "engine/CCountedPointer.h"

class CEngineLandscapeMap;
class CLandscapeLayerMesh;
class CWaterPatchMesh;
class CBankFileAsyncData;
class CEngineLandscapePatch : public CMovableResource {
private:
    bool LoadTextures(float distance_from_camera_squared);             // 0x00BF4130
public:
    CEngineLandscapeMap* Map;
    CLandscapeLayerMesh* LayerMeshList;
    unsigned short* FastAccessTextureIDs;
    unsigned short FastAccessTextureIDCount;
    CWaterPatchMesh* WaterPatch;
    long FilePos;
    long FileDataSize;
    C3DBoundingBox BoundingBox;
    unsigned short MapX;
    unsigned short MapY;
    bool TexturesLoaded : 1;
    bool HasForegroundVB : 1;
    bool ForegroundCanDraw : 1;
    bool InForegroundRange : 1;
    bool ForegroundNeeded : 1;
    CCountedPointer<CBankFileAsyncData> LoadingPatch;
};
FABLE_STATIC_ASSERT(sizeof(CEngineLandscapePatch) == 72);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, Map) == 4);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, FastAccessTextureIDs) == 12);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, FastAccessTextureIDCount) == 16);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, WaterPatch) == 20);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, BoundingBox) == 32);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, MapX) == 56);
FABLE_STATIC_ASSERT(offsetof(CEngineLandscapePatch, LoadingPatch) == 64);

bool CEngineLandscapePatch::LoadTextures(float distance_from_camera_squared)
{
    if (!TexturesLoaded) {
        TexturesLoaded = true;
        for (long n = 0; n < FastAccessTextureIDCount; n++) {
            const CGraphicInfoFrame* frame = NEngineInternal::GPResourceManager->GetTerrainTexture(FastAccessTextureIDs[n]);
            if (!frame->IsLoaded())
                TexturesLoaded = false;
        }
    }
    NEngineInternal::GPLandscapeRenderer->AddFrameForegroundTexturesUsed(FastAccessTextureIDs, FastAccessTextureIDCount, distance_from_camera_squared);
    return TexturesLoaded;
}
