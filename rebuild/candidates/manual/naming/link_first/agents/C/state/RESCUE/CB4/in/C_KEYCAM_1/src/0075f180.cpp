// CTCCameraPointScriptedSpline::CKeyCamera::CKeyCamera(pos, look direction, fov, roll, shuttle speed, duration, pause time) -- value constructor of one key of the camera path
// Leaf: ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABVC3DVector@@0MMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F180, 107 bytes. Callee: CCharString() 0x0099E4B0. Called by EditUpdateInsert 0x0075E460 and at 0x0075ED2E.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

CTCCameraPointScriptedSpline::CKeyCamera::CKeyCamera(const C3DVector& pos, const C3DVector& look_direction, float fov, float roll,
    float shuttle_speed, float duration, float pause_time)
    : DeltaIndex(0), Pos(pos), LookDirection(look_direction), FOV(fov), Roll(roll), ShuttleSpeed(shuttle_speed), Duration(duration), PauseTime(pause_time),
      SpeedFraction(0)
{
}
