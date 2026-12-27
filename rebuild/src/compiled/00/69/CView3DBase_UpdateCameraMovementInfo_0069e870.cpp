// NDisplayView::CView3DBase::UpdateCameraMovementInfo(const CCamera&) -- the current camera becomes the last one; from the third update on the movement is known
// Leaf: ?UpdateCameraMovementInfo@CView3DBase@NDisplayView@@IAEXABVCCamera@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E870, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#include "engine/NDisplayView_CView3DBase.h"

void NDisplayView::CView3DBase::UpdateCameraMovementInfo(const CCamera& camera)
{
    CameraMovementInfo.LastCam = CameraMovementInfo.CurrentCam;
    CameraMovementInfo.CurrentCam = camera;
    if (CameraMovementInfo.NoUpdates > 2) {
        CameraMovementInfo.MovementVector = CameraMovementInfo.LastCam.PeekWorldPos() - CameraMovementInfo.CurrentCam.PeekWorldPos();
        CameraMovementInfo.MovementVectorValid = true;
    }
    else
        ++CameraMovementInfo.NoUpdates;
}
