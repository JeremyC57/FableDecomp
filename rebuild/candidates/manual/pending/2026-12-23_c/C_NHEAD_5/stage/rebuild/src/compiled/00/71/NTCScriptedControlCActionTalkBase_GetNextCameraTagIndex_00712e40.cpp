// NTCScriptedControl::CActionTalkBase::GetNextCameraTagIndex(long current_index) -- pick the next conversation camera tag: the current one when tags are off, 0 for a demon door, a random opening tag (0/1/2 when far enough away for the facing camera), otherwise keep the current tag one time in three or step through the side-specific set (left side 4/0/2/6, right side 1/3/2/6, re-pointing default tag 6 left or right), then latch the side from the first pick
// Leaf: ?GetNextCameraTagIndex@CActionTalkBase@NTCScriptedControl@@IAEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00712E40, 464 bytes incl. three jump tables, `ret 4`. Ego_r.pdb
//   ?GetNextCameraTagIndex@CActionTalkBase@NTCScriptedControl@@IAEJJ@Z (protected).
// Callees: rand 0x00BFEB16 (CRT import thunk). Globals: GlobalUseCameraTags 0x01380C30 (Ego_d.pdb), the camera line
//   CameraLine 0x013BAD00, DefaultCameraTags 0x013BAD18.
// Shape: each branch calls rand() % 3 itself (`switch (rand() % 3)` / `if (rand() % 3 == 0) return current_index;`); VC7.1
//   hoists the identical call + idiv above the `current_index == -1` test, and only then loads current_index into edi
//   before `or esi,-1` and the call, as retail does (a shared `long r = rand() % 3;` local scheduled the load after the call
//   and rotated the DefaultCameraTags base registers).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS
#define FABLE_RETAIL_CACTIONTALKBASE_RESETLASTCAMERATAGINDEX
#define FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS
#define FABLE_RETAIL_CACTIONTALKBASE_SPEECH_CAMERA
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_TAG_ACCESSORS
#include <stdlib.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"

long NTCScriptedControl::CActionTalkBase::GetNextCameraTagIndex(long current_index)
{
    if (!GlobalUseCameraTags)
        return current_index;
    if (ParentIsDemonDoor)
        return 0;
    long result = -1;
    if (current_index == -1) {
        switch (rand() % 3) {
        case 0: result = 0; break;
        case 1: result = 1; break;
        case 2: result = FarEnoughAwayForFacingCamera ? 2 : 0; break;
        }
    } else {
        if (rand() % 3 == 0)
            return current_index;
        switch (CameraLine) {
        case CAMERA_LINE_NONE:
            result = rand() % (long)(DefaultCameraTags.size() - 1);
            break;
        case CAMERA_LINE_LEFT:
            switch (rand() % 4) {
            case 0: result = 4; break;
            case 1: result = 0; break;
            case 2:
                if (current_index == 4 || current_index == 0 || !FarEnoughAwayForFacingCamera) result = current_index;
                else result = 2;
                break;
            case 3:
                result = 6;
                DefaultCameraTags[6].CameraPosition = NConversationTypes::POS_LEFT;
                break;
            }
            break;
        case CAMERA_LINE_RIGHT:
            switch (rand() % 4) {
            case 0: result = 1; break;
            case 1: result = 3; break;
            case 2:
                if (current_index == 1 || current_index == 3 || !FarEnoughAwayForFacingCamera) result = current_index;
                else result = 2;
                break;
            case 3:
                result = 6;
                DefaultCameraTags[6].CameraPosition = NConversationTypes::POS_RIGHT;
                break;
            }
            break;
        }
    }
    if (CameraLine == CAMERA_LINE_NONE) {
        switch (result) {
        case 0: case 4: CameraLine = CAMERA_LINE_LEFT; break;
        case 1: case 3: CameraLine = CAMERA_LINE_RIGHT; break;
        }
    }
    return result;
}
