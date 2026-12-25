// CTCCameraPointScriptedSpline::CKeyCamera::operator=(const CKeyCamera& other) -- memberwise assignment
// Leaf: ??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075EF00, 111 bytes. Callee: CCharString::operator= 0x0099EFB0 (EventName). Called by the STLport copy helpers 0x0075F0E0 and 0x0075F130 and by insert 0x0075FAE0.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

CTCCameraPointScriptedSpline::CKeyCamera& CTCCameraPointScriptedSpline::CKeyCamera::operator=(const CKeyCamera& other)
{
    DeltaIndex = other.DeltaIndex;
    Pos = other.Pos;
    LookDirection = other.LookDirection;
    FOV = other.FOV;
    Roll = other.Roll;
    ShuttleSpeed = other.ShuttleSpeed;
    Duration = other.Duration;
    PauseTime = other.PauseTime;
    EventName = other.EventName;
    SpeedFraction = other.SpeedFraction;
    return *this;
}
