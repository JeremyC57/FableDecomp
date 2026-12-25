// CTCCameraPointScriptedSpline::CKeyCamera::CKeyCamera(const CKeyCamera& other) -- copy constructor: default-construct the event name, then assign every field
// Leaf: ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075F1F0, 122 bytes. Callees: CCharString() 0x0099E4B0, CCharString::operator= 0x0099EFB0.
// Model: the shared engine/CTCCameraPointScriptedSpline.h (CKeyCamera, 56 bytes, Ego_r.pdb); the element is the nested class, as in both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "engine/CTCCameraPointScriptedSpline.h"

CTCCameraPointScriptedSpline::CKeyCamera::CKeyCamera(const CKeyCamera& other)
{
    Pos = other.Pos;
    LookDirection = other.LookDirection;
    FOV = other.FOV;
    ShuttleSpeed = other.ShuttleSpeed;
    Duration = other.Duration;
    PauseTime = other.PauseTime;
    EventName = other.EventName;
    Roll = other.Roll;
    SpeedFraction = other.SpeedFraction;
    DeltaIndex = other.DeltaIndex;
}
