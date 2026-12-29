// CEngineWaterBackgroundSubPatch::TesselatePatch(CTesselationData&) -- hand the patch's buffers to the tessellator of its water type and take the bridge buffers back.
// Leaf: ?TesselatePatch@CEngineWaterBackgroundSubPatch@@QAE_NAAVCTesselationData@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFD290, 256 bytes including the switch tables.
// Callee: CLandscapeTesselatorBase::TesselatePatch @ 0x00BE3910 on the water renderer's Tesselator +0x564 (lake, river, old, ice) or
//   SeaTesselator +0x584 (sea) @ 0x01436E54.
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_TESSELATEPATCH_DECL
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_ACCESSORS   // WaterType as the PDB's enum
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD   // engine/EWaterType.h: the enumerators
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22   // the base class CMovableResource
#include "engine/EWaterType.h"
#define FABLE_EWATERTYPE_DEFINED   // the subpatch header brings its own enum else
#include "engine/CEngineWaterBackgroundSubPatch.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CLandscapeTesselatorBase.h"
#define FABLE_RETAIL_CTESSELATIONDATA_BUFFER_ACCESSORS
#define FABLE_RETAIL_CTESSELATIONDATA_POLYCOUNT_ACCESSORS
#include "engine/CTesselationData.h"
namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

bool CEngineWaterBackgroundSubPatch::TesselatePatch(CTesselationData& data)
{
    data.SetIndexBuffer(IndexBuffer);
    for (int i = 0; i < 4; ++i) {
        data.SetBridgeIndexBuffer(i, BridgeIndexBuffers[i]);
        data.SetBridgeVertexBuffer(i, BridgeVertexBuffers[i]);
        data.SetBridgePolyCount(i, BridgePolyCount[i]);
    }
    bool result = false;
    switch (WaterType) {
    case WATER_TYPE_LAKE:
    case WATER_TYPE_RIVER:
    case WATER_TYPE_OLD:
    case WATER_TYPE_ICE:
        result = NEngineInternal::GPWaterRenderer->Tesselator.TesselatePatch(&data, this);
        break;
    case WATER_TYPE_SEA:
    case WATER_TYPE_REFLECTIVE_SEA:
    case WATER_TYPE_NON_REFLECTIVE_SEA:
        result = NEngineInternal::GPWaterRenderer->SeaTesselator.TesselatePatch(&data, this);
        break;
    }
    for (int j = 0; j < 4; ++j) {
        BridgeIndexBuffers[j] = data.GetBridgeIndexBuffer(j);
        BridgeVertexBuffers[j] = data.GetBridgeVertexBuffer(j);
        BridgePolyCount[j] = static_cast<unsigned short>(data.GetBridgePolyCount(j));
    }
    return result;
}
