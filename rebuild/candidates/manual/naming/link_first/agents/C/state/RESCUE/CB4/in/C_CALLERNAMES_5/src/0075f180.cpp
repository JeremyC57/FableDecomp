// CKeyCamera::CKeyCamera(const C3DVector& pos, const C3DVector& lookDirection, float fov, float roll, float shuttleSpeed, float duration, float pauseTime) -- value constructor of one camera-path key (the manifest's CManagerShadowedSpotLight label is a byte-twin propagation)
// Leaf: ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABVC3DVector@@0MMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F180, length 107 bytes. Callee: CCharString::CCharString() @ 0x0099E4B0.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Layout (PDB CKeyCamera, 0x38, no vtable): DeltaIndex +0x00 (zeroed first), Pos +0x04, LookDirection +0x10, FOV +0x1c,
//   Roll +0x20, ShuttleSpeed +0x24, Duration +0x28, PauseTime +0x2c, EventName (CCharString) +0x30, SpeedFraction +0x34.
// Shape: C3DVector copies are its inline memberwise copy constructor (direct [esi+N] stores); the five floats are
//   init-list copies (the scheduler interleaves them), then the default CCharString constructor, then SpeedFraction = 0.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

CTCCameraPointScriptedSpline::CKeyCamera::CKeyCamera(const C3DVector& pos, const C3DVector& lookDirection, float fov, float roll, float shuttleSpeed, float duration, float pauseTime)
    : DeltaIndex(0), Pos(pos), LookDirection(lookDirection), FOV(fov), Roll(roll), ShuttleSpeed(shuttleSpeed), Duration(duration),
      PauseTime(pauseTime), SpeedFraction(0)
{
}
