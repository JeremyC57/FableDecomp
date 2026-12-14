// Leaf: ?AttackHero@CMurderTwistAssassinGuard@CV_MurderTwistFinalScript@NScript@@AAEXXZ
// Flags: /O2 /Oy /W3
// Identity: direct call from the original guard Main and both PDB PUBLIC32 records.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
#define FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
#include "engine/CV_MurderTwistFinalScript.h"
#include "engine/CGameScriptInterfaceBase.h"

inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp) {}

void NScript::CV_MurderTwistFinalScript::CMurderTwistAssassinGuard::AttackHero()
{
    Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
    Game.EntitySetAsKillable(Me, true, true);
    Game.EntitySetAsDamageable(Me, true);
    Game.SetIsPushableByHero(Me, true);
    Game.EntitySetAsUseMovementInActions(Me, true);
    Me.SetFriendsWithEverythingFlag(false);
    if (MyEntityHandle.IsValid())
        MyEntityHandle.Release();
}