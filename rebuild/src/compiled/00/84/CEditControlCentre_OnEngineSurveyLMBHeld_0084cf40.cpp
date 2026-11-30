// NCameraModes::CBase::SetRightStickLookAround(const C2DVector&) -- store the right-stick look-around vector
// Leaf: ?SetRightStickLookAround@CBase@NCameraModes@@QAEXABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084CF40: the vector's two words copied to this +0x90 / +0x94 (RightStickVector), `ret 4`.
// NF552 (2026-11-30; F548-1 item 1, PLAN2 P5a class move, NF524 port_onto_header / R522-7): was the free stand-in
//   ?OnEngineSurveyLMBHeld@@YIXPAVCEditControlCentre@@HPAVC3DVector@@@Z on row-local CEditControlCentre / C3DVector models. Now the member
//   engine/NCameraModes_CBase.h declares (FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER; RightStickVector +0x90, LeftStickVector +0x98 as the
//   header's _CYLINDER_INPUT accessor reads), in the Ego_r.pdb / FableWin.pdb spelling ?SetRightStickLookAround@CBase@NCameraModes@@QAEXABVC2DVector@@@Z,
//   which the table binds to this address from the landed caller CGameCameraManager::SetRightStickLookAroundVector 0x00697B10.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCameraModes_CBase.h"

namespace NCameraModes {
void CBase::SetRightStickLookAround(const C2DVector& vector)
{
    RightStickVector = vector;
}
}
