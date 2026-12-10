// CLandscapeBackgroundTreeNode::UpdateStaticLOD(double update_timeout, bool is_preloading, CEngineStaticMapFileBlockManager* file_block_manager)
// -- static (preload) LOD pass over the background tree: past the time budget report still loading; reset the camera update threshold;
// pick the wanted band; finish a pending load task first; a loaded patch is reloaded as a tree or at the remapped band when its LOD is
// wrong; a split branch reloads as a patch once the band no longer needs the split, else recurses into both halves; an empty node starts a
// patch or tree load (preloading when the node is outside the frustum) and processes it (LS_LOADING_STATUS_SUCCESS 1 / LOADING 2 / FAILED 3)
// Leaf: ?UpdateStaticLOD@CLandscapeBackgroundTreeNode@@QAE?AW4LS_LOADING_STATUS@@N_NPAVCEngineStaticMapFileBlockManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF8810, 912 bytes (`ret 10h`).
// Names: self Ego_r.pdb 00a40e40 / FableWin.pdb 02de4630; parameters and locals from FableWin.pdb (update_timeout, is_preloading,
//   file_block_manager; cam_pos, desired_band, remapped_patch_band, patch, visibility_flag, branch; status, status0 / status1,
//   inside_frustrum in blocks); LS_LOADING_STATUS enumerators from Ego_r.pdb (LS_LOADING_STATUS_SUCCESS 1, _LOADING 2, _FAILED 3).
// FableWin debug body 02de4630 gives the statement order (its asserts are compiled out in retail): HasSubPatchLoadInfo test,
//   GFGetFastSubFrameTimer budget, cam_pos (dead in retail), CameraUpdateThreshold.Set(C3DVector(0,0,0), 0), the bands, ProcessLoadTask
//   for a pending task, GetPatch / GetSplitBranch (inline), PeekLOD / GetBranch (inline: spelled as the members LODBand / LeftBranch /
//   RightBranch they return), then GPCamera->ClipWorldSpaceBoundingBox(BoundingBox) (inline in retail 0x00BF8A96..0x00BF8B2E; the
//   one-argument FableWin copy 02CCA370, engine/CEngineCamera.h opt-in) and the patch / tree load task with !inside_frustrum.
// The dot product in the inlined clip is Z, Y, X (0x00BF8B03 `fmul st(3)` on the Z pair first): FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX.
// Callees: GFGetFastSubFrameTimer 0x009E1C70, GetDesiredLODBand 0x00BF7DF0, ProcessLoadTask 0x00BF84C0, StartTreeLoadTask 0x00BF6530,
//   StartPatchLoadTask 0x00BF65B0, itself (both halves), the sub-node's IsPatch (slot 4); global NEngineInternal::GPCamera 0x01436EA0.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_SET
#define FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_GETEDGESTRIP
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_UPDATEBACKGROUNDLOD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_STATICLOD
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
enum LS_LOADING_STATUS { LS_LOADING_STATUS_SUCCESS = 1, LS_LOADING_STATUS_LOADING = 2, LS_LOADING_STATUS_FAILED = 3 };
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CEngineCamera.h"
#include "engine/NEngineInternal.h"

double __fastcall GFGetFastSubFrameTimer();         // 0x009E1C70

LS_LOADING_STATUS CLandscapeBackgroundTreeNode::UpdateStaticLOD(double update_timeout, bool is_preloading,
                                                                CEngineStaticMapFileBlockManager* file_block_manager)
{
    if (!HasSubPatchLoadInfo)
        return LS_LOADING_STATUS_SUCCESS;
    if (GFGetFastSubFrameTimer() > update_timeout)
        return LS_LOADING_STATUS_LOADING;
    C3DVector cam_pos = NEngineInternal::GPCamera->PeekCameraPos();
    bool visibility_flag = true;
    CameraUpdateThreshold.Set(C3DVector(0.0f, 0.0f, 0.0f), 0.0f);
    long desired_band = 8;
    long remapped_patch_band = 8;
    if (FirstNonSplitBand < 8) {
        desired_band = GetDesiredLODBand();
        remapped_patch_band = GetLodBandInfo(desired_band).OptimizedBandRemap;
    }
    if (AsyncLoadTask) {
        LS_LOADING_STATUS status = ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
        if (status != LS_LOADING_STATUS_SUCCESS)
            return status;
    }
    CLandscapeBackgroundPatch* patch = GetPatch();
    CLandscapeBackgroundSubNodeSplitBranch* branch = GetSplitBranch();
    if (patch) {
        if (desired_band < FirstNonSplitBand) {
            if (StartTreeLoadTask(file_block_manager, false))
                return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
            return LS_LOADING_STATUS_FAILED;
        }
        if (patch->LODBand > remapped_patch_band) {
            if (StartPatchLoadTask(remapped_patch_band, file_block_manager, false))
                return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
            return LS_LOADING_STATUS_FAILED;
        }
        if (patch->LODBand < remapped_patch_band) {
            if (StartPatchLoadTask(remapped_patch_band, file_block_manager, false))
                return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
            return LS_LOADING_STATUS_FAILED;
        }
        return LS_LOADING_STATUS_SUCCESS;
    }
    if (branch) {
        if (FirstNonSplitBand < 8 && desired_band >= FirstNonSplitBand) {
            if (StartPatchLoadTask(remapped_patch_band, file_block_manager, false))
                return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
            return LS_LOADING_STATUS_FAILED;
        }
        LS_LOADING_STATUS left = branch->LeftBranch.UpdateStaticLOD(update_timeout, is_preloading, file_block_manager);
        LS_LOADING_STATUS right = branch->RightBranch.UpdateStaticLOD(update_timeout, is_preloading, file_block_manager);
        if (left == LS_LOADING_STATUS_FAILED || right == LS_LOADING_STATUS_FAILED)
            return LS_LOADING_STATUS_FAILED;
        if (left == LS_LOADING_STATUS_LOADING || right == LS_LOADING_STATUS_LOADING)
            return LS_LOADING_STATUS_LOADING;
        return LS_LOADING_STATUS_SUCCESS;
    }
    bool inside_frustrum = NEngineInternal::GPCamera->ClipWorldSpaceBoundingBox(BoundingBox);
    if (FirstNonSplitBand < 8) {
        if (StartPatchLoadTask(GetLodBandInfo(LastBand).OptimizedBandRemap, file_block_manager, !inside_frustrum))
            return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
        return LS_LOADING_STATUS_FAILED;
    }
    if (StartTreeLoadTask(file_block_manager, !inside_frustrum))
        return ProcessLoadTask(desired_band, update_timeout, is_preloading, file_block_manager);
    return LS_LOADING_STATUS_FAILED;
}
