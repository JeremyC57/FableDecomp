// CEnginePrimitiveOcclusionManager::GetOccludedFrames(CEnginePrimitiveOcclusionInfo& info) -- take in the last visibility result, then return the number of frames the primitive has been occluded
// Leaf: ?GetOccludedFrames@CEnginePrimitiveOcclusionManager@@QAEJAAVCEnginePrimitiveOcclusionInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B2FAC0. Callee: CheckVisibilityResult 0x00B2F8E0.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SELFROWS_P2_R2U71P2_1
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SELFROWS_GETOCCLUDEDFRAMES
#include "engine/CEnginePrimitiveOcclusionManager.h"
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_MANAGER_FRIEND
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEnginePrimitiveOcclusionInfo.h"

long CEnginePrimitiveOcclusionManager::GetOccludedFrames(CEnginePrimitiveOcclusionInfo& info)
{
    CheckVisibilityResult(info);
    return info.InvisibleFrames;
}
