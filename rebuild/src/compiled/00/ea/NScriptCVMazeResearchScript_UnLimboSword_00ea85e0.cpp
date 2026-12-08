// NScript::CV_MazeResearchScript::UnLimboSword() -- wait (one script frame at a time) until the UNLIMBO cutscene flag is set, then,
//   unless the thread is terminating, take the sword out of limbo and make it fully transparent
// Leaf: ?UnLimboSword@CV_MazeResearchScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EA85E0, 175 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?UnLimboSword@CV_MazeResearchScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; std::map<CCharString,bool>::operator[] 0x008ADF10; CCharString
//   0x0099EBF0 / ~ 0x0099EAE0; CGameScriptInterface NewScriptFrame (slot 7), EntitySetInLimbo (slot 453), EntitySetAlpha (slot 510)
//   through Game +0x40. String 0x012EE5D4 "UNLIMBO".
// Layout: engine/CV_MazeResearchScript.h (new header): Sword +0x4c, cs_flags +0x58.
// Shape: the script WAIT_UNTIL macro (rotated loop, trailing terminate test); the flag is kept in bl across the string dtor.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_MazeResearchScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CV_MazeResearchScript::UnLimboSword()
{
    while (!cs_flags["UNLIMBO"]) {                                   // WAIT_UNTIL(cs_flags["UNLIMBO"])
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetInLimbo(Sword, false, true);
    Game->EntitySetAlpha(Sword, 0.0f, true);
}