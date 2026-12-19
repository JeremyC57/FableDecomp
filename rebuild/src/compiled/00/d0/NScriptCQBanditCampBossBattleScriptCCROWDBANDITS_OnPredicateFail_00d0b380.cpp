// NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::OnPredicateFail -- when the hero killed the entity, one more angry bandit is needed (++ParentClass.AngryBanditNeeded)
// Leaf: ?OnPredicateFail@CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D0B380, 60 bytes, thiscall. Slot 5 of the entity vtable 0x012C95F0 (read from retail .rdata).
// Identity: PDB ?OnPredicateFail@CCROWDBANDITS@CQ_BanditCampBossBattleScript@NScript@@EAEXXZ (the header declares the override); the slot is in LEFT_SMALL (data-referenced only).
// Shape: as the landed CQ_ArenaScript::CSUMMONED_CREATURE::OnPredicateFail 0x00F1B1B0: Me.MsgIsKilledBy("SCRIPT_NAME_HERO") (slot 18);
//   AngryBanditNeeded is the script's +0x68 (engine/CQ_BanditCampBossBattleScript.h).
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CQ_BanditCampBossBattleScript.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS
#define FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_CROWDBANDITS_CTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_BanditCampBossBattleScript.h"
void NScript::CQ_BanditCampBossBattleScript::CCROWDBANDITS::OnPredicateFail()
{
    if (Me.MsgIsKilledBy("SCRIPT_NAME_HERO"))
        ++ParentClass.AngryBanditNeeded;
}
