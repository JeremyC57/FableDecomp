// CEngineLandscapePatch::RenderForegroundWater() -- queue the patch's water mesh with the water renderer: type 4 and type 5 meshes into their own lists, type 8 together with the patch bounding box, anything else into the general list
// Leaf: ?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF44A0, 208 bytes.
// Callees: CArray<CWaterPatchMesh*>::push_back(const T&) 0x00BF5EA0 (out of line) and vector::_M_insert_overflow 0x00BF5DB0,
//   CArray<pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back(const T&) 0x00BF5FE0.
// Layout: engine/CEngineLandscapeMap.h (CEngineLandscapePatch: WaterPatch +0x14, BoundingBox +0x20). The water renderer 0x01436E54,
//   its render lists and CWaterPatchMesh are the shared headers' classes too.
// Shape: the body is the inline CEngineWaterRenderer::AddForegroundWaterPatchToRenderList (FableWin.pdb and Ego_d.pdb; no copy in retail),
//   forced here. The shared push_back is expanded at its first two calls (cross-jumped into one tail) and called for the last two.
// Flags: none
#define FABLE_RETAIL_CARRAY_PUSHBACK   // CArray::push_back, which the PDBs name for these lists
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31   // the body of vector::push_back expanded in it, as in 0x00BF5EA0 and 0x00BF5FE0
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26   // the growth 0x00BF5EE0 calls 0x00BF5B50 / 0x00BF5BB0 (__fastcall)
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_CWATERPATCHMESH
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD   // engine/EWaterType.h: the enumerators
#define FABLE_RETAIL_PASS22_WATER_ORIGINAL_COMPLETE_OWNER   // engine/CEngineWaterRenderer.h: the class with all its member functions
#define FABLE_RETAIL_CENGINEWATERRENDERER
#define FABLE_RETAIL_CENGINEWATERRENDERER_ADDFOREGROUNDWATERPATCH
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER   // complete, for CCountedPointer<CBankFileAsyncData> in the patch
#include "fable_compiler.h"
#include "engine/EWaterType.h"
#include "engine/C3DBoundingBox.h"
#include "engine/CWaterPatchMesh.h"
#include "engine/CEngineWaterRenderer.h"
#include "engine/CEngineLandscapeMap.h"   // CEngineLandscapePatch

namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

FABLE_FORCEINLINE void CEngineWaterRenderer::AddForegroundWaterPatchToRenderList(CWaterPatchMesh* const patch, C3DBoundingBox& box)
{
    if (patch->WaterType == WATER_TYPE_REFLECTIVE_SEA)
        SeaReflectiveForegroundRenderList.push_back(patch);
    else if (patch->WaterType == WATER_TYPE_NON_REFLECTIVE_SEA)
        SeaNonReflectiveForegroundRenderList.push_back(patch);
    else if (patch->WaterType == WATER_TYPE_ICE)
        IceForegroundRenderList.push_back(std::pair<C3DBoundingBox, CWaterPatchMesh*>(box, patch));
    else
        ForegroundRenderList.push_back(patch);
}

void CEngineLandscapePatch::RenderForegroundWater()
{
    if (WaterPatch)
        NEngineInternal::GPWaterRenderer->AddForegroundWaterPatchToRenderList(WaterPatch, BoundingBox);
}
