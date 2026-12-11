// Leaf: ?Main@CV_HauntedHouseScript@NScript@@UAEXXZ
// Flags: /O2 /Oy /W3 /d2inlT73
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_CSINGINGSTONE
#define FABLE_RETAIL_CV_HAUNTEDHOUSE_DECLS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CV_HauntedHouseScript.h"
#include "engine/CEntityScriptBinding.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/TRetVoid.h"
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other)
{
    CBaseClass::operator=(other);
    PImp = other.PImp;
    return *this;
}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const
{
    if (PImp.IsNull()) return NullCoord;
    return PImp->GetPos();
}
template <> CSpawnedFunc<NScript::CV_HauntedHouseScript>::CSpawnedFunc(const CCharString&, unsigned long, NScript::CV_HauntedHouseScript*, void (NScript::CV_HauntedHouseScript::*)());   // 0x00E95F10
template <> CEntityScriptBinding<NScript::CV_HauntedHouseScript>::CEntityScriptBinding(const CCharString&, NScript::CV_HauntedHouseScript*, TAllocFunc, unsigned long);   // 0x00E95390 (ICF: one body for every T)

#include "engine/CQ_OakValeBanditRaidScript.h"
#include "engine/CV_SingingStonesScript.h"
long FABLE_FASTCALL GFCharStringToInt(const CCharString&);              // 0x0099E7F0

void NScript::CV_SingingStonesScript::CSingingStone::Init()
{
    MyStoneNumber = GFCharStringToInt(Me.GetDataString());
    MyParticleEmitter = Game.GetThingWithScriptName("M_WispMarker" + Me.GetDataString());
    Game.MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    switch (MyStoneNumber) {
    case 0:
        Game.SetReadableObjectTextTag(Me, "TEXT_QST_060_NAME_A");
        break;
    case 1:
        Game.SetReadableObjectTextTag(Me, "TEXT_QST_060_NAME_B");
        break;
    case 2:
        Game.SetReadableObjectTextTag(Me, "TEXT_QST_060_NAME_C");
        break;
    case 3:
        Game.SetReadableObjectTextTag(Me, "TEXT_QST_060_NAME_D");
        break;
    }
}

void FABLE_FASTCALL KillAllThingsInVector(CGameScriptInterfaceBase&, const std::vector<CScriptThing>&, bool);
void NScript::CQ_OakValeBanditRaidScript::DepopulateLevel()
{
    std::vector<CScriptThing> bandits;
    Game.GetAllThingsWithScriptName("OakValeBanditRaidBandit", bandits);
    KillAllThingsInVector(Game, bandits, false);
}

CScriptBase* FABLE_FASTCALL NScript::CV_HauntedHouseScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CV_HauntedHouseScript(data, game);
}

inline NScript::CV_HauntedHouseScript::CV_HauntedHouseScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<NScript::CQ_SunnyvaleMasterData>(data, game)
{
}

// The generated script has a constant-false branch before each candle loop.
inline void NScript::CV_HauntedHouseScript::Main()
{
    TRetVoid _Fail_Val;
    bool DoneThisBefore = false;
    CScriptThing FXBarrier;
    CScriptThing Forcefield1;
    CScriptThing Forcefield2;
    std::vector<CScriptThing> Candles;
    while (!Game.IsQuestCompleted("Q_TraderEscort")) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!DoneThisBefore && Game.IsRegionLoaded("HauntedHouse")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            FXBarrier = Game.GetThingWithScriptName("PreBarrierHere");
            Forcefield1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_01", FXBarrier.GetPos(), "", 0.0f, false, false);
            Forcefield2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_02", FXBarrier.GetPos(), "", 0.0f, false, false);
            CScriptThing CellarDoor = Game.GetThingWithScriptName("HH_CellarDoor");
            Game.SetThingAsUsable(CellarDoor, false);
            CScriptThing LockableDoor = Game.GetThingWithScriptName("DoorToLock");
            Game.EntitySetAsDrawable(LockableDoor, false);
            Game.GetAllThingsWithScriptName("CandleToLight", Candles);
            if (false) {} else for (long i = 0; i < Candles.size(); ++i) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.EntitySetLightAsOn(Candles[i], false);
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoneThisBefore = true;
        }
        if (FXBarrier.IsAlive() && Forcefield1.IsDead() && Forcefield2.IsDead()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Forcefield1 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_01", FXBarrier.GetPos(), "", 0.0f, false, false);
            Forcefield2 = Game.CreateEffect("NEW_RED_FORCEFIELD_IDLE_SMALL_02", FXBarrier.GetPos(), "", 0.0f, false, false);
        }
        if (DoneThisBefore && !Game.IsRegionLoaded("HauntedHouse")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            DoneThisBefore = false;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (Forcefield1.IsAlive() && Forcefield2.IsAlive()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.RemoveThing(Forcefield1, false, true);
        Game.RemoveThing(Forcefield2, false, true);
    }
    AddEntityScriptBinding(new CEntityScriptBinding<CV_HauntedHouseScript>("M_UndeadHere", this, &CM_UndeadHere::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_HauntedHouseScript>("HHUndead", this, &CHHUndead::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_HauntedHouseScript>("M_QuestControl", this, &CM_QuestControl::Alloc, 0));
    AddEntityScriptBinding(new CEntityScriptBinding<CV_HauntedHouseScript>("M_HeroInsideHouse", this, &CM_HeroInsideHouse::Alloc, 0));
    PostAddScriptedEntities();
    Game.PostAddScriptedEntities();
    AddSpawnedFunction(new CSpawnedFunc<CV_HauntedHouseScript>("CheckRegionLeaving", 0, this, &CV_HauntedHouseScript::CheckRegionLeaving), CCharString(""));
    while (!InHouse) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (!Game.IsRegionLoaded("HauntedHouse")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.GetAllThingsWithScriptName("CandleToLight", Candles);
        if (false) {} else for (long i = 0; i < Candles.size(); ++i) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetLightAsOn(Candles[i], false);
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (Game.IsRegionLoaded("HauntedHouse") && !InHouse) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (false) {} else for (long i = 0; i < Candles.size(); ++i) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.EntitySetLightAsOn(Candles[i], true);
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    while (!CellarDoorOpen) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    if (false) {} else for (long i = 0; i < Candles.size(); ++i) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.EntitySetLightAsOn(Candles[i], false);
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}
