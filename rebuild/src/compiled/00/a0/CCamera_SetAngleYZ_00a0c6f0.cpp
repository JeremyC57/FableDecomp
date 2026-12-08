// CCamera::SetAngleYZ(float angle) -- set the camera's pitch (in turns): rebuild the forward vector from its own heading and the new pitch, set the up vector to (its heading, the new pitch, 1) as retail does, then normalise both
// Leaf: ?SetAngleYZ@CCamera@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0C6F0, 315 bytes, thiscall `ret 4`.
// Shape: FableWin.pdb /Od 0x030F62E0: forward / up declared first, forward.InitialiseFromAngles(Forward.GetAngleXY(), angle, 1.0f),
//   up.Initialise(Up.GetAngleXY(), angle, 1.0f) (the plain component store, not the angle construction), RHSet.Init(up, forward),
//   RHSet.Normalise() (C3DVector::AccurateNormalise 0x00A14440 on Up then Forward).
// Header opt-ins: new add-only FABLE_RETAIL_CCAMERA_SETANGLEYZ (engine/CCamera.h, declaration); existing FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
//   for the inline ?Init@CRightHandedSet@@QAEXABVC3DVector@@0@Z body FableWin calls here (expanded in retail, 0x00A0C7E4..0x00A0C812); the
//   rest as the landed sibling SetAngleXY 0x00A0C570. Earlier drafts (318v315) had the &Forward CSE: the FableWin statement order fixes it.
// Grade: RELOCATION_MATCH (b1208 run 19, first grade)
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_GETANGLEYZ
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_CRIGHTHANDEDSET_NORMALISE
#define FABLE_RETAIL_CCAMERA_SETANGLEYZ
#include "engine/CCamera.h"

void CCamera::SetAngleYZ(float angle)
{
    C3DVector forward;
    C3DVector up;
    forward.InitialiseFromAngles(RHSet.GetForward().GetAngleXY(), angle, 1.0f);
    up.Initialise(RHSet.GetUp().GetAngleXY(), angle, 1.0f);
    RHSet.Init(up, forward);
    RHSet.Normalise();
}