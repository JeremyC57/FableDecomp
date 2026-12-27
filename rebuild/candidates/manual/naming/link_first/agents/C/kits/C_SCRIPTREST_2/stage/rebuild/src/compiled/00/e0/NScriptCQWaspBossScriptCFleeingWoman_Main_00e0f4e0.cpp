// NScript::CQ_WaspBossScript::CFleeingWoman::Main() -- fleeing-woman entity script
// Leaf: ?Main@CFleeingWoman@CQ_WaspBossScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 35: identity reg 00e0ed53 "FleeingWoman" in 00e0ea40; Alloc 00e0f400; vtable 012e0234 slot 1; PDB ?Main@CFleeingWoman@CQ_WaspBossScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CFleeingWoman::Main (wave3/labels_alloc.tsv); PDB ?Main@CFleeingWoman@CQ_WaspBossScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CQ_WASPBOSSSCRIPT_FLEEINGWOMAN
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/NScript_CQ_WaspBossScript.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* thing = PImp.operator->(); if (!thing) return NullCoord; return thing->GetPos(); }   // 0x004AA980
void __fastcall FadeOutAndKillEntity(const CScriptThing& thing, float seconds, bool kill, bool removeOnFade);
class NScript::CQ_WaspBossScript::CFleeingWoman : public CEntityScriptBase {
protected:
    CQ_WaspBossScript* ParentClass;                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    bool Talked;                                        // +0x1c
    virtual void Main();                                // slot 1
};

void NScript::CQ_WaspBossScript::CFleeingWoman::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->WB_ScreamingVillagerDistance)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing target = Game->GetThingWithScriptName("FleeingWomanEscapePos");
    if (!IsActiveThreadTerminating()) {
        for (;;) {
            if (!Talked && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->WB_ScreamingVillagerScreamsDistance)) {
                if (IsActiveThreadTerminating())
                    return;
                Talked = true;
                long conversation = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, "TEXT_QST_072_WOMAN_FLEES_10", false, Me, Game->GetHero());
            }
            if (!scripted.IsPerformingScriptTask()) {
                if (IsActiveThreadTerminating())
                    return;
                scripted.MoveToPosition(target.GetPos(), 1.0f, ENTITY_MOVE_RUN, false, true);
            }
            if (IsDistanceBetweenThingsUnder(Me, target, 2.0f))
                break;
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        FadeOutAndKillEntity(Me, pGlobalScriptDef->WB_ScreamingVillagerFadeOutTime, true, true);
    }
}