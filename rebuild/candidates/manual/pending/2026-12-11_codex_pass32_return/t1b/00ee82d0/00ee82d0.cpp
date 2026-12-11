// Leaf: ?Main@CCS_OakValeRevisitedScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: a discarded conditional temporary leaves the entry zero and
// loop alignment. Removing it gives 172 / 181 bytes. FableWin bounds the
// live statements, but does not identify the original folded expression.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "rebuild_abi.h"
#include "engine/CCS_OakValeRevisitedScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"

// Editor at +0xe0 calls the script command with story entry 100.
void FABLE_FASTCALL AddLogbookStoryEntry(long);

void NScript::CCS_OakValeRevisitedScript::Main()
{
    TRetVoid _Fail_Val;
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    true ? (void)0 : (void)Game.IsRegionLoaded("OakBay");
    while (!Game.IsRegionLoaded("OakBay")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    AddLogbookStoryEntry(100);
    OakVale();
}
