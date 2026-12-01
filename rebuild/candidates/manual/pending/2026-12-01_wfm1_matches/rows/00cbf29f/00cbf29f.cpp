// 00cbf29f CutsceneCameraPreloader
// Leaf: ?CutsceneCameraPreloader@@YI_NAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@_NPAJ@Z
// Flags: /O1 /Oy /Gr
// Inline-budget: StartsWith expands at all six sites, as in this translation unit's RunCutsceneMacro.
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_WHITESPACE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_NSCRIPT
class C3DVector;
class CRightHandedSet;
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#include "engine/CASuspendableProcess.h"
#include "engine/NProgressDisplay.h"

extern CGameScriptInterfaceBase* pDSTGame;

bool FABLE_FASTCALL CutsceneCameraPreloader(std::vector<CCharString>& OurMacro, bool checkforpreloadflag, long* tc)
{
    bool adjusttc = true;
    int msize = OurMacro.size();
    if (checkforpreloadflag) {
        for (int c = 0; c < msize; c++) {
            if (OurMacro[c].StartsWith("DoCameraPreloading"))
                return false;
        }
    }
    pDSTGame->CameraSetCameraPreloadFlag(true);
    for (int c = 0; c < msize; c++) {
        if (OurMacro[c].StartsWith("StartTimeCode"))
            adjusttc = false;
        if (OurMacro[c].StartsWith("UseCamera") || OurMacro[c].StartsWith("CameraLookAt")
            || OurMacro[c].StartsWith("CameraLookBetween") || OurMacro[c].StartsWith("CameraFOVLookBetween")) {
            int firstspace = OurMacro[c].FindCharPos(' ');
            ++firstspace;
            int end = OurMacro[c].GetLength();
            int comma = OurMacro[c].FindCharPos(',');
            if (comma != -1)
                end = comma;
            CCharString cameraname = OurMacro[c].GetSubString(firstspace, end);
            cameraname.RemoveWhiteSpaceBeginEnd();
            pDSTGame->CameraUseCameraPoint(cameraname, 0, 0, -1.0f, 0, -1);
        }
    }
    pDSTGame->CameraSetCameraPreloadFlag(false);
    if (adjusttc)
        *tc = 0;
    CCharString Region = pDSTGame->GetRegionName();
    while (!pDSTGame->IsRegionLoadedAndPreloaded(Region)) {
        NProgressDisplay::DisplayProgress("", -1.0f, false, false);
        if (CASuspendableProcess::GetPActiveProcess() && CASuspendableProcess::GetPActiveProcess()->IsSuspendableProcessStopping())
            break;
        pDSTGame->NewScriptFrame();
    }
    return true;
}
