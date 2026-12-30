// CKeyCamera::operator=(const CKeyCamera& other) -- assignment of a 0x38-byte scripted-camera key (floats and two vectors copied, the event name through CCharString::operator=)
// Leaf: ??4CKeyCamera@CTCCameraPointScriptedSpline@@QAEAAV01@ABV01@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075EF00, length 111 bytes.
// Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0 (EventName at +0x30).
// Label: the manifest's "CEnginePrimitive2DText::operator=" is propagated; the callers are the CKeyCamera vector helpers
// (_Copy_backward @ 0x0075F0E0 steps 0x38 bytes, the insert @ 0x0075FAE0 -- the landed _Uninit_copy<CKeyCamera*> @ 0x0075F3E0
// names the element), and the PDB CKeyCamera is exactly 56 bytes with this layout.
// Shape: the memberwise copy written out in the body (VC7.1 out-lines a record whose member has its own assignment): the
// floats as dwords, each C3DVector (a plain POD) as a nested record copy (`lea` of both sides + three moves), the
// CCharString through its operator=, SpeedFraction last; returns *this.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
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
