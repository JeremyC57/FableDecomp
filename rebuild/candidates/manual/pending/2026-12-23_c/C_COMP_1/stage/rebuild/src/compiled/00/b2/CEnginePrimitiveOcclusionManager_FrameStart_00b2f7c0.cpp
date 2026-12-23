// Leaf: ?FrameStart@CEnginePrimitiveOcclusionManager@@UAEXABVCEngineComponentParams@@@Z
// CEnginePrimitiveOcclusionManager::FrameStart -- invalidate occlusion on a new scene or excessive camera translation/turn, then remember current camera position/direction. Retail00b2f7c0 complete230bytes ret4,10int3 padding. A member of the shared retail class since 2026-12-23 (slot 1 of vftable 0x012A124C; Ego_r.pdb and FableWin.pdb). CameraDesc WorldPosition+40 (camera+54),LookVector+1b4. Angle threshold uses doubleturn-to-radian pool0124f2b8 and intrinsiccos.
#include <math.h>
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONMANAGER_SET
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_LOOKFOV
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CEnginePrimitiveOcclusionManager.h"
#include "engine/CEngineCamera.h"
namespace NEngineInternal { extern CEngineCamera* GPCamera; } //01436ea0

void CEnginePrimitiveOcclusionManager::FrameStart(const CEngineComponentParams&)
{
    InvalidateOcclusion = false;
    C3DVector position = NEngineInternal::GPCamera->PeekCameraPos();
    C3DVector direction = NEngineInternal::GPCamera->PeekLookVector();
    if (NewSceneFlag) {
        NewSceneFlag = false;
        InvalidateOcclusion = true;
    } else if ((position - LastCameraPosition).GetMagnitude() > MaxCameraPositionStep
               || direction.Dot(LastCameraDirection) < cos(MaxCameraAngleStep * (double)6.2831855f)) {
        InvalidateOcclusion = true;
    }
    LastCameraPosition = position;
    LastCameraDirection = direction;
}