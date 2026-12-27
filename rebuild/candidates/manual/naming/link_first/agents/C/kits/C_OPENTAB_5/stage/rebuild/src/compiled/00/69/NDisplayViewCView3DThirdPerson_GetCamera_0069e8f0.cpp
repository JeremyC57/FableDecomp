// NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo&) -- the camera with which the world is drawn
// Leaf: ?GetCamera@CView3DThirdPerson@NDisplayView@@UAE?AVCCamera@@ABVCInterpolationInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E8F0, `ret 8`, slot 4 of the class table 0x0125C7F8.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: NDisplayView::CViewBase::PeekWorld 0x00640010, CWorld::GetCurrentRenderCamera.
#define FABLE_RETAIL_CWORLD
#include "engine/CInterpolationInfo.h"
#include "engine/CWorld.h"
#include "engine/NDisplayView_CView3DThirdPerson.h"

CCamera NDisplayView::CView3DThirdPerson::GetCamera(const CInterpolationInfo& info)
{
    return PeekWorld().GetCurrentRenderCamera(info);
}
