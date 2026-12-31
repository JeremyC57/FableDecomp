// NScript::CQ_HeroSoulsGuildmasterScript::CGuardInWoods::Main() -- wait for guildmaster cutscene then target hero until terminated.
// Leaf: ?Main@CGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ
// Naming wave 25: ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30 (Ego_r.pdb / FableWin.pdb: global class, const)
//   is declared on the global CEntityScriptBase the entity derives from (the landed SetPredicate rows' empty-base model; the vptr /
//   Game / Me fields stay on the entity: empty-base layout, bytes unchanged); was CGuardInWoods::SetPredicate / IsActiveThreadTerminating (non-const).
// Native00D864B0 length176; predicate VT012C32F0 CIsThingAlive(copy4ABE90/dtor4AA840), SetPredicateF35B10, terminatingF35B30.
// Game real slots7 NewScriptFrame6E7410,70 GetHero891CA0,451 GiveThingBestEnemyTarget8A0260.
// Parent native PlayedGuildMasterCS+49 and GuardInWoodsCount+50 corroborate donor5D/64 (base shrunk14).
// Naming wave 35: identity reg 00d84eff "GuardInWoods" in 00d84d60; Alloc 00d86390; vtable 012d4bb8 slot 1; PDB ?Main@CGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CGuardInWoods::Main (wave3/labels_alloc.tsv); PDB ?Main@CGuardInWoods@CQ_HeroSoulsGuildmasterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CGuardInWoods@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_HeroSoulsGuildmasterScript moved into NScript); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EScriptAIPriority.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
namespace NScript {
class CQ_HeroSoulsGuildmasterScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    unsigned char BaseState[0x48];
    bool PlayedBriarCS, PlayedGuildMasterCS, PlayedGuildCS, OutsideWoodGuardsAttack, GiveWarningCutscene;
    fable_i32 GuardInWoodsCount, DistanceReached;
    class CGuardInWoods;
};
class CQ_HeroSoulsGuildmasterScript::CGuardInWoods : public CEntityScriptBase {
public:
    CQ_HeroSoulsGuildmasterScript* Parent; void* Master;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}
FABLE_STATIC_ASSERT(offsetof(NScript::CQ_HeroSoulsGuildmasterScript,PlayedGuildMasterCS)==0x49);
void NScript::CQ_HeroSoulsGuildmasterScript::CGuardInWoods::Main()
{
    SetPredicate(NScript::CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (!IsActiveThreadTerminating()) {
        while (!Parent->PlayedGuildMasterCS) {
            Game->NewScriptFrame(); if (IsActiveThreadTerminating()) return;
        }
        if (!IsActiveThreadTerminating()) {
            Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
            do { Game->NewScriptFrame(); } while (!IsActiveThreadTerminating());
        }
    }
}
