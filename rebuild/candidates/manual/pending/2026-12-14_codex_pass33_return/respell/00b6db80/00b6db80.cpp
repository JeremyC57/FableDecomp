// Leaf: ?CloseStaticMap@CEngineWaterRenderer@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER
#include "engine/CEngineWaterRenderer.h"
#include "engine/CBankFileAsyncData.h"

void CEngineWaterRenderer::CloseStaticMap()
{
    if (HaveBackgroundSea) {
        SeaBackgroundVertexBuffer.Uninitialise();
        SeaBackgroundVertexCount = 0;
        SeaBackgroundIndexBuffer.Uninitialise();
        SeaBackgroundPolyCount = 0;
        HaveBackgroundSea = false;
    }
    if (LoadingSea.Data) {
        CBankFileAsyncData::DiscardAsyncData(LoadingSea);
        LoadingSea.ReleaseData();
        LoadingSeaEntry.ReleaseData();
    }
    StaticMapBankFile = 0;
}
