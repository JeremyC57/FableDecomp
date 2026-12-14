// Leaf: ?UploadTextureMorphsToEngine@CTCAppearanceMorphBase@@QAEXAAVCIEngine@@PBV?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@_NM@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CIEngine.h"

extern bool g_bTextureMorphsEnabled;

void CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine& engine,
    const std::set<long>* ids, bool flag, float amount)
{
    if (g_bTextureMorphsEnabled) {
        DoMorphUpdate();
        const CArray<CEngineTextureMorph>& morphs = GetMeshTextureMorphs()->OriginalMeshTextureMorphs.Morphs;
        engine.UpdateTextureMorphCache(morphs, flag, amount, ids);
    }
}
