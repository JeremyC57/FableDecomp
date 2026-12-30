// CKeyCamera::CKeyCamera(const CKeyCamera& other) -- copy constructor of a camera key frame: default-construct the event name, then copy every field (the name through CCharString::operator=)
// Leaf: ??0CKeyCamera@CTCCameraPointScriptedSpline@@QAE@ABV01@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075F1F0, length 122 bytes.
// Callees: CCharString::CCharString() @ 0x0099E4B0, CCharString::operator=(const CCharString&) @ 0x0099EFB0.
// Model: CKeyCamera from Ego_r.pdb (56 bytes): DeltaIndex +0, Pos +4, LookDirection +0x10, FOV +0x1c, Roll +0x20,
// ShuttleSpeed +0x24, Duration +0x28, PauseTime +0x2c, EventName +0x30 (CCharString), SpeedFraction +0x34.
// Shape: a user copy constructor whose body assigns in retail's store order (the two vectors as struct copies through
// re-based pointers, the scalars, the name, then Roll, SpeedFraction and DeltaIndex); EventName's default constructor
// runs first as the only member with one.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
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
