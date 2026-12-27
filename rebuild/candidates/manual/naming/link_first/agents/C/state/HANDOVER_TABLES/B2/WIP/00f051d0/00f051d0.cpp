// Work in progress for 0x00F051D0, not a row: the donor text on the shared headers, 1,240 bytes for 1,224. See README.md in this folder.
// Leaf: ?Main@CAT_Phase3Guard@CQ_AmbushTradersScript@NScript@@EAEXXZ
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_MAIN
#include "engine/TRetVoid.h"
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_AmbushTradersScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
inline CScriptThing::~CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
class NScript::CQ_AmbushTradersScript::CAT_Phase3Guard : public CEntityScriptBase {
protected:
    CQ_AmbushTradersScript& ParentClass;                // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CQ_AmbushTradersScript::CAT_Phase3Guard::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase sehMe;
    Game->SetWanderCentrePoint(Me, Me.GetPos());
    Game->SetWanderMinDistance(Me, 0.0f);
    Game->SetWanderMaxDistance(Me, pGlobalScriptDef->AmbushTradersPhase2GuardWanderDistance);
    Game->SetScriptingStateGroup(Me, (EScriptingStateGroups)4);
    CScriptThing spy = Game->GetThingWithScriptName("AT_ConvoySpy");
    if (false) { } else for (long idx = 0; idx < ParentClass.AllBandits.size(); ++idx) {
        if (ParentClass.AllBandits[idx].IsAlive() && spy.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game->EntitySetThingAsAllyOfThing(spy, ParentClass.AllBandits[idx]);
            Game->EntitySetThingAsAllyOfThing(ParentClass.AllBandits[idx], spy);
        }
    }
    if (spy.IsAlive()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game->EntitySetThingAsEnemyOfThing(Me, spy);
        Game->EntitySetThingAsEnemyOfThing(spy, Me);
    }
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    Game->EntitySetThingAsEnemyOfThing(Game->GetHero(), Me);
    Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
    while (!(ParentClass.QuestFailed || ParentClass.QuestFinished)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (sehMe.IsValid()) sehMe.Release();
    while (!Game->StartScriptingEntity(Me, sehMe, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing Exit = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    if (Exit.IsAlive()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (sehMe.IsValid()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            sehMe.MoveToPosition(Exit.GetPos(), 1.0f, (EScriptEntityMoveType)1, false, true);
        }
        while (!IsDistanceBetweenThingsUnder(Me, Exit, 2.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        FadeOutAndKillEntity(Me, 1.0f, true, true);
    }
    while (true) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
