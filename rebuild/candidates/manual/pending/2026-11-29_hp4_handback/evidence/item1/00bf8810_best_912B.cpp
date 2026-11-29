#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATIC_LOD
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_SHADOWFRUSTRUM_PASS22
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_SET
#include "fable_compiler.h"
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CEngineCamera.h"
double GFGetFastSubFrameTimer();
namespace NEngineInternal {
    extern CEngineCamera* GPCamera;
}
FABLE_FORCEINLINE bool IsBoxOutsideFrustum(const C3DBoundingBox& BoundingBox)
{
    for (long i = 0; i < 4; ++i) {
        const CPlane& plane = NEngineInternal::GPCamera->PeekFrustrumPlane(i);
        float nx = plane.Normal.X;
        float ny = plane.Normal.Y;
        float nz = plane.Normal.Z;
        float x = nx > 0.0f ? BoundingBox.PeekMinCoord().X : BoundingBox.PeekMaxCoord().X;
        float y = ny > 0.0f ? BoundingBox.PeekMinCoord().Y : BoundingBox.PeekMaxCoord().Y;
        float z = nz > 0.0f ? BoundingBox.PeekMinCoord().Z : BoundingBox.PeekMaxCoord().Z;
        if (x * nx + y * ny + z * nz > plane.Distance)
            return false;
    }
    return true;
}
LS_LOADING_STATUS CLandscapeBackgroundTreeNode::UpdateStaticLOD(double time_limit, bool force, CEngineStaticMapFileBlockManager* manager)
{
    if (!HasSubPatchLoadInfo)
        return LS_LOADED;
    if (time_limit < GFGetFastSubFrameTimer())
        return LS_LOADING;
    CameraUpdateThreshold.Set(C3DVector(0.0f, 0.0f, 0.0f), 0.0f);
    long desired_band = 8;
    long patch_band = 8;
    if (FirstNonSplitBand < 8) {
        desired_band = GetDesiredLODBand();
        patch_band = GetLodBandInfo(desired_band).OptimizedBandRemap;
    }
    if (AsyncLoadTask) {
        LS_LOADING_STATUS status = ProcessLoadTask(desired_band, time_limit, force, manager);
        if (status != LS_LOADED)
            return status;
    }
    CLandscapeBackgroundPatch* patch = GetPatch();
    CLandscapeBackgroundSubNodeSplitBranch* branch = GetSplitBranch();
    if (patch) {
        if (desired_band < FirstNonSplitBand) {
            if (StartTreeLoadTask(manager, false))
                return ProcessLoadTask(desired_band, time_limit, force, manager);
            return LS_FAILED;
        }
        if (patch->LODBand > patch_band) {
            if (StartPatchLoadTask(patch_band, manager, false))
                return ProcessLoadTask(desired_band, time_limit, force, manager);
            return LS_FAILED;
        }
        if (patch->LODBand < patch_band) {
            if (StartPatchLoadTask(patch_band, manager, false))
                return ProcessLoadTask(desired_band, time_limit, force, manager);
            return LS_FAILED;
        }
        return LS_LOADED;
    }
    if (branch) {
        if (FirstNonSplitBand < 8 && desired_band >= FirstNonSplitBand) {
            if (StartPatchLoadTask(patch_band, manager, false))
                return ProcessLoadTask(desired_band, time_limit, force, manager);
            return LS_FAILED;
        }
        LS_LOADING_STATUS left = branch->LeftBranch.UpdateStaticLOD(time_limit, force, manager);
        LS_LOADING_STATUS right = branch->RightBranch.UpdateStaticLOD(time_limit, force, manager);
        if (left == LS_FAILED || right == LS_FAILED)
            return LS_FAILED;
        if (left == LS_LOADING || right == LS_LOADING)
            return LS_LOADING;
        return LS_LOADED;
    }
    bool outside = IsBoxOutsideFrustum(BoundingBox);
    bool started;
    if (FirstNonSplitBand < 8)
        started = StartPatchLoadTask(GetLodBandInfo(LastBand).OptimizedBandRemap, manager, !outside);
    else
        started = StartTreeLoadTask(manager, !outside);
    if (started)
        return ProcessLoadTask(desired_band, time_limit, force, manager);
    return LS_FAILED;
}
