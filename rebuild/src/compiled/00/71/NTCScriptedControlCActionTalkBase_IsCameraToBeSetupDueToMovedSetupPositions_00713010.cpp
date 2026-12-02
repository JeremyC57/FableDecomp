// NTCScriptedControl::CActionTalkBase::IsCameraToBeSetupDueToMovedSetupPositions(const CSubtitledMessage::CCameraTag&) -- compare the current looking-from/looking-at positions against the camera-tag setup positions; retail length 0x12e bytes, helper @ 0x00712340 and tolerance globals @ 0x012654e8/0x012654ec.
// Leaf: ?IsCameraToBeSetupDueToMovedSetupPositions@CActionTalkBase@NTCScriptedControl@@ABE_NABVCCameraTag@CSubtitledMessage@@@Z
// Name: Ego_r.pdb 0x00727010 / FableWin.pdb 0x025617B0 ?IsCameraToBeSetupDueToMovedSetupPositions@CActionTalkBase@NTCScriptedControl@@ABE_N
//   ABVCCameraTag@CSubtitledMessage@@@Z (private const; the tag is the global class CSubtitledMessage's nested CCameraTag), and the callee
//   0x00712340 ?GetCameraSetupPositions@CActionTalkBase@NTCScriptedControl@@ABEXABVCCameraTag@CSubtitledMessage@@AAPBVCThing@@AAVC3DVector@@12@Z
//   (Ego_r 0x00726530 / FableWin 0x025619A0, private const).
// wfr3 C12 (2026-12-02): the tag comes from engine/CSubtitledMessage.h (CSubtitledMessage::CCameraTag) instead of a row-local
//   NTCScriptedControl::CSubtitledMessage stand-in, C3DVector from engine/C3DVector.h; both members are private const as in the PDBs.
//   No engine header defines NTCScriptedControl::CActionTalkBase (engine/CTCBase.h forward-declares it), so its layout view stays here.
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include <math.h>
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/C3DVector.h"
#include "engine/CSubtitledMessage.h"

class CThing;
namespace NTCScriptedControl {
class CActionTalkBase {
public:
    unsigned char _pad_0x00[0x74];
    C3DVector ThingLookingFromPos; // PDB +0x78; native +0x74 (four-byte smaller CArray)
    C3DVector ThingLookingAtPos;   // PDB +0x84; native +0x80
    bool ThingLookingPosSet;       // native +0x8c
    bool ParentIsDemonDoor;        // native +0x8d
    bool GettingUp;                // native +0x8e
private:
    bool IsCameraToBeSetupDueToMovedSetupPositions(const CSubtitledMessage::CCameraTag&) const;
    void GetCameraSetupPositions(const CSubtitledMessage::CCameraTag&, const CThing*&, C3DVector&,
                                 const CThing*&, C3DVector&) const; // 0x00712340
};
}

extern const float CameraSetupVerticalTolerance;   // 0x012654e8, 0.25f
extern const float CameraSetupHorizontalTolerance; // 0x012654ec, 0.8f

bool NTCScriptedControl::CActionTalkBase::IsCameraToBeSetupDueToMovedSetupPositions(
    const CSubtitledMessage::CCameraTag& tag) const
{
    if (ParentIsDemonDoor || !ThingLookingPosSet || !GettingUp)
        return false;

    const CThing* cameraThing = 0;
    C3DVector cameraPosition(0.0f, 0.0f, 0.0f);
    const CThing* targetThing = 0;
    C3DVector targetPosition(0.0f, 0.0f, 0.0f);
    GetCameraSetupPositions(tag, cameraThing, cameraPosition, targetThing, targetPosition);

    C3DVector targetOffset;
    targetOffset.X = ThingLookingAtPos.X - targetPosition.X;
    targetOffset.Y = ThingLookingAtPos.Y - targetPosition.Y;
    targetOffset.Z = ThingLookingAtPos.Z - targetPosition.Z;
    C3DVector cameraOffset;
    cameraOffset.X = ThingLookingFromPos.X - cameraPosition.X;
    cameraOffset.Y = ThingLookingFromPos.Y - cameraPosition.Y;
    cameraOffset.Z = ThingLookingFromPos.Z - cameraPosition.Z;

    if (fabsf(cameraOffset.Z) > CameraSetupVerticalTolerance ||
        fabsf(targetOffset.Z) > CameraSetupVerticalTolerance)
        return true;
    if (sqrtf(targetOffset.Y * targetOffset.Y + targetOffset.X * targetOffset.X) > CameraSetupHorizontalTolerance)
        return true;
    if (!(sqrtf(cameraOffset.Y * cameraOffset.Y + cameraOffset.X * cameraOffset.X) > CameraSetupHorizontalTolerance))
        return false;
    return true;
}