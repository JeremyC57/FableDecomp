// CGlobal_WatchForHeroDeathScript::WatchForHeroDeath() -- the global script's watch loop: while the script thread runs, pump frames while the hero is valid and alive; once not, pump frames and look again
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EE8FE0, length 153 bytes (padded to 160).
// Callees: CScriptBase::IsActiveThreadTerminating @ 0x00CB7940 (on `this`), the game interface (Game +0x40) virtual slots 70
//          (+0x118, GetHero) and 7 (+0x1c, NewScriptFrame), CScriptThing's slots 75 (+0x12c, IsAlive) and 61 (+0xf4, IsUnconscious).
// Shape: `while (!IsActiveThreadTerminating())` around an inner `while (alive && !unconscious) { NewScriptFrame(); if (terminating) return; }`
// and a trailing `if (terminating) return; NewScriptFrame();` -- both loops rotated (the valid test duplicated at the inner loop's
// bottom, the `lea esp,[esp]` alignment pad before its head). Layout: engine/CGlobal_WatchForHeroDeathScript.h
// (base CLevelScriptNoMasterBase, Game +0x40).
// Leaf: ?WatchForHeroDeath@CGlobal_WatchForHeroDeathScript@NScript@@QAEXXZ
// Re-port (agent DEF65, run mainsa; PRIORITY beh71): the row-local stand-ins (CScriptBase_Retail, CGameScriptInterface_Calls, CScriptThing_Calls)
//   replaced by the shared engine/CGlobal_WatchForHeroDeathScript.h (base CLevelScriptNoMasterBase, the first LF_BCLASS in Ego_r.pdb and
//   FableWin.pdb), engine/CGameScriptInterfaceBase.h and engine/CScriptThing.h. The former local labels "IsValid" / "IsDead" / "Pump" were
//   CScriptThing::IsAlive (slot 75) / IsUnconscious (slot 61) and CGameScriptInterfaceBase::NewScriptFrame (slot 7). Same bytes.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CGlobal_WatchForHeroDeathScript.h"

void NScript::CGlobal_WatchForHeroDeathScript::WatchForHeroDeath()
{
    while (!IsActiveThreadTerminating()) {
        while (Game->GetHero().IsAlive() && !Game->GetHero().IsUnconscious()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
    }
}
// Naming (NF502 scope route, R499-5): CGlobal_WatchForHeroDeathScript moved into NScript from the PDB spelling (was ?WatchForHeroDeath@CGlobal_WatchForHeroDeathScript@@QAEXXZ); body unchanged
