// NCameraModes::CBase::SetLeftStickLookAround(const C2DVector&) -- store the left-stick look-around vector
// Leaf: ?SetLeftStickLookAround@CBase@NCameraModes@@QAEXABVC2DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084CF60: the vector's two words copied to this +0x98 / +0x9C (LeftStickVector), `ret 4`.
// NF553 (2026-11-30; F552-6, NF539-1 elimination test, R522-7 port_onto_header): was the free stand-in
//   ?OnEngineSurveyLMBHeld@@YIXPAVCEditControlCentre@@HPAVC3DVector@@@Z on row-local CEditControlCentre / C3DVector models. Now the member
//   engine/NCameraModes_CBase.h declares (FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER; LeftStickVector +0x98, next to RightStickVector +0x90,
//   the retail layout the landed sibling 0x0084CF40 SetRightStickLookAround writes), in the Ego_r.pdb / FableWin.pdb spelling
//   ?SetLeftStickLookAround@CBase@NCameraModes@@QAEXABVC2DVector@@@Z. Name by elimination (NF539-1): within NCameraModes::CBase it is the
//   only PDB name of signature `void (const C2DVector&)` that no address binds (SetRightStickLookAround is 0x0084CF40's), and 0x0084CF60
//   is the only unproven address of that body shape in the class (the only other same-shape bodies are other classes' setters).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/NCameraModes_CBase.h"

namespace NCameraModes {
void CBase::SetLeftStickLookAround(const C2DVector& vector)
{
    LeftStickVector = vector;
}
}
