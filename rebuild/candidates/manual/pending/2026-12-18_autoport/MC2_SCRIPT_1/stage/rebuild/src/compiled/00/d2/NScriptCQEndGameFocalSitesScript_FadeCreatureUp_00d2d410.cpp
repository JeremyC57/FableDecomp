// CQ_EndGameFocalSitesScript::FadeCreatureUp(CScriptThing) -- spawned by CBattleMinion::Main for each minion: raise its alpha from 0 to 1 in 0.1 steps, pausing 0.05 s per step, and stop early if the creature dies or the thread is terminating
// Leaf: ?FadeCreatureUp@CQ_EndGameFocalSitesScript@NScript@@QAEXVCScriptThing@@@Z
// Name: Ego_r.pdb (0x00D369F0) + FableWin.pdb (0x036EA330); spawned as "ParentClass." "FadeCreatureUp" by the landed CBattleMinion::Main 0x00D2D1A0, which binds this member function.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D2D410, 282 bytes (288 with padding), `ret 0Ch` (the by-value CScriptThing, destroyed by the callee: three inlined ~CScriptThing copies).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; the thing's slot 75 IsAlive (+0x12c)
//   behind the inlined null-safe wrapper; through Game (+0x40) EntitySetAlpha (slot 510, +0x7f8) and Pause (slot 376, +0x5e0).
//   Constants 0.1f (0x0122EE58), 1.0f (0x0122DED8), 0.05f (immediate 0x3D4CCCCD).
// Levers: none. The dead-creature exit keeps the script's terminate check before its return (retail tests it and both arms release the thing).
#include "fable_compiler.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29
#include "engine/CQ_EndGameFocalSitesScript.h"
#include "engine/CGameScriptInterfaceBase.h"
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
namespace NScript {
void CQ_EndGameFocalSitesScript::FadeCreatureUp(CScriptThing creature)
{
    for (float alpha = 0.0f; alpha <= 1.0f; alpha += 0.1f) {
        if (!creature.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game.EntitySetAlpha(creature, alpha, true);
        Game.Pause(0.05f);
    }
}
}   // namespace NScript
