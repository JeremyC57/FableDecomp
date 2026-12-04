#define FABLE_RETAIL_CAMERA_BASE_STATE_INIT
// Leaf: ??0CBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#include "engine/NCameraModes_Types.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
CBase::CBase(CGameCameraManager& cameraManager, const CDefPointer<const CCameraModeDef>& cameraModeDef)
    : DefaultFOV(0.2f), DefaultRollAngle(0.0f), DefaultObservedPositionZOffset(0.0f), CameraManager(cameraManager),
      PCameraModeDef(cameraModeDef), CameraFOV(0.2f), RollAngle(0.0f), ObservedPositionZOffset(0.0f),
      RightStickVector(0.0f, 0.0f), LeftStickVector(0.0f, 0.0f), ViewOccluded(false)
{
    LookAt.Acceleration = LookAt.Position = LookAt.Velocity = C3DVector(0.0f, 0.0f, 0.0f);
    LookAt.CullPhysics = true;
    GoTo.Acceleration = GoTo.Position = GoTo.Velocity = C3DVector(0.0f, 0.0f, 0.0f);
    GoTo.CullPhysics = true;
}
}