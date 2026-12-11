// Leaf: ?Main@CHTE_AmbushPoint@CQ_HangingTreeEvilScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
// Inferred: VC7.1's conditional temporary initializes the otherwise unread frame
// word. Omitting this folded expression gives 174 / 187 bytes. Its original
// spelling and position are unknown. FableWin records no extra local.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_HANGING_TREE_EVIL_AMBUSH_POINT
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "engine/CQ_HangingTreeEvilScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
#include "engine/TRetVoid.h"

void NScript::CQ_HangingTreeEvilScript::CHTE_AmbushPoint::Main()
{
    TRetVoid _Fail_Val;
    while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 35.0f)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    true ? (void)0 : (void)Me.GetDataString();
    ParentClass.SpawnEnemies(Me.GetPos(), Me.GetDataString(), 2);
    ParentClass.SpawnEnemies(Me.GetPos(), "CREATURE_BS_GUARD_CROSSBOW", 1);
    Game.RemoveThing(Me, false, true);
}
