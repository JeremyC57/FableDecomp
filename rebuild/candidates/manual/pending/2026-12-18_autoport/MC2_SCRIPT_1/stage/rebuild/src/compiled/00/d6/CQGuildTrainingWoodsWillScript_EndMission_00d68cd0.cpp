// NScript::CQ_GuildTrainingWoodsWillScript::EndMission() -- wait one script frame at a time until the mission is over, then mark it succeeded unless the script thread is terminating
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D68CD0, length 59 bytes.
// Callees: CScriptBase::IsActiveThreadTerminating @ 0x00CB7940 (landed), CGameScriptInterface slot 7
// NewScriptFrame (+0x1c) through the quest's interface pointer at +0x40.
// Layout: the retail quest-script base is 0x48 bytes (CScriptBase 0x40 + interface pointer + one word); the
// Ego_r.pdb members sit 0x14 higher (debug containers), so PDB MissionSucceeded +0x5c / MissionOver +0x5e
// are retail +0x48 / +0x4a.
// Shape: `while (!MissionOver) { NewScriptFrame(); if (terminating) return; }` rotated into an entry test and
// a bottom test with the 6-byte `lea ebx,[ebx]` alignment pad; the final `if (!terminating) MissionSucceeded = true`.
// Name fix (MC2, 2026-12-18): respelled into namespace NScript on the shared engine/CQ_GuildTrainingWoodsWillScript.h -- the
//   leaf was ?EndMission@CQ_GuildTrainingWoodsWillScript@@QAEXXZ; Ego_r.pdb (0x00D82D00) + FableWin.pdb (0x03775450) spell
//   ?EndMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ, the symbol the new row DoMission 0x00D68AE0 calls. Same bytes.
// Leaf: ?EndMission@CQ_GuildTrainingWoodsWillScript@NScript@@QAEXXZ
#include "fable_compiler.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_GUILD_WOODS_WILL_MAIN_PASS32
#define FABLE_RETAIL_GUILD_WOODS_WILL_DOMISSION_PASS34
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_GuildTrainingWoodsWillScript.h"

void NScript::CQ_GuildTrainingWoodsWillScript::EndMission()
{
    while (!MissionOver) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (!IsActiveThreadTerminating())
        MissionSucceeded = true;
}
