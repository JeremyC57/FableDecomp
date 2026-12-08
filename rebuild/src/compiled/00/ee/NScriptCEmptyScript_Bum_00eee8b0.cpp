// NScript::CEmptyScript::Bum() -- debug bodge thread: every script frame, while the function-local flag `buttocks` is set, activate the
//   "Bodge_mungery" quest once and clear the flag (nothing in retail sets it; a debugger / watch toggle)
// Leaf: ?Bum@CEmptyScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEE8B0, 106 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?Bum@CEmptyScript@NScript@@QAEXXZ (tier 1b: bound by landed callers).
// Static: Ego_r.pdb S_LDATA32 `buttocks` (bool) inside Bum's S_GPROC32 scope (Ego_r.symbols.txt record 4561476): a function-local static,
//   retail 0x0143E960 in .bss (zero-initialised; its only two references are this function's read and clear).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940; CGameScriptInterface ActivateQuest (slot 276) / NewScriptFrame (slot 7) through
//   Game +0x40; CCharString 0x0099EBF0 / ~ 0x0099EAE0. String 0x012F5988 "Bodge_mungery".
// Model: engine/CEmptyScript.h, add-only opt-in FABLE_RETAIL_CEMPTYSCRIPT_BUM (declaration).
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CEMPTYSCRIPT_BUM
#include "fable_string.h"
#include "engine/CEmptyScript.h"
#include "engine/CGameScriptInterface.h"

void NScript::CEmptyScript::Bum()
{
    static bool buttocks;
    while (!IsActiveThreadTerminating()) {
        if (buttocks) {
            if (IsActiveThreadTerminating())
                return;
            Game->ActivateQuest("Bodge_mungery");
            buttocks = false;
        }
        Game->NewScriptFrame();
    }
}