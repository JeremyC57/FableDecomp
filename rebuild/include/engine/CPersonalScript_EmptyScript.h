#ifndef FABLE_ENGINE_CPERSONALSCRIPT_EMPTYSCRIPT_H
#define FABLE_ENGINE_CPERSONALSCRIPT_EMPTYSCRIPT_H
#include "engine/CEmptyData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
// Original PDB owner 0x60; retail CScriptBase is 0x14 bytes smaller, so ReachedGoalInStealthMission is +0x48.
class CPersonalScript_EmptyScript : public CLevelScriptBase<CEmptyData> {
public:
    typedef CPersonalScript_EmptyScript TMyClass;
    typedef CEmptyData TMyMasterScriptData;
    CPersonalScript_EmptyScript(CScriptDataBase*,CGameScriptInterfaceBase&);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*,CGameScriptInterfaceBase&);
    static CCharString FABLE_FASTCALL StatGetClassName();
    static CScriptDataBase* (FABLE_FASTCALL * FABLE_FASTCALL StatGetMasterScriptDataAlloc())();
    virtual void RegisterMain();
    virtual void Main();
    bool ReachedGoalInStealthMission;
    void InitialiseVariables();
    void CheckForHeroActions();
    class CCrate1;
    class CCrate2;
    class CCrateDeathMarker;
    class CWhispie;
    class CBanditWalker;
    class CLookAtMe1;
    class CTrappedMan;
    class CCinemaMan;
    class CKillMan;
    class CSwordChest;
    class CArcherMan;
    class CTriggerCrate;
    class CStealthGuard;
    class CGoalChest;
    class CScrumpyCrate;
    class CDoor;
    class CBeggar;
    class CUndeadDude;
    class COpinionMan;
    class CTestPos;
    class CWalker;
    class CChatter1;
    class CChatter2;
    class CLeader;
    class CFollower;
    class CMeanBandit;
    class CGhostDude;
    class CUndeadFellow;
    class CVillager;
    class CTestPerson;
    void ChangeAlpha(CScriptThing);
    void TestNewThreadSpawningStuff();
};
// PDB: CArcherMan 0x1c, ParentClass is a reference +0x14 and PMasterData a pointer +0x18.
// Native Alloc00ef2420 allocates0x1c, stores vtable012f61ec, ParentClass and PMasterData. Its slot1 is00ef71e0.
class CPersonalScript_EmptyScript::CArcherMan : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CArcherMan(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CChatter2 : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CChatter2(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CChatter1 : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CChatter1(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
#ifdef FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
// Retail opt-in (chunk 799): the other 27 entity classes bound by CPersonalScript_EmptyScript::Main 0x00EF0090, the same shape as
// CArcherMan above (Ego_r.pdb nested classes of CPersonalScript_EmptyScript, 0x1c each; every Alloc is a landed
// CPersonalScript_EmptyScript::C<Name>::Alloc row whose address Main stores in the binding, binding-name literal = class name less its C).
// Opt-in because the landed entity Mains (CWhispie 0x00EF1690, CTrappedMan 0x00EF1E10, ...) define their own class bodies.
class CPersonalScript_EmptyScript::CTestPerson : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CTestPerson(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CMeanBandit : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
#ifdef FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY
    CMeanBandit(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#else
    CMeanBandit(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#endif
    CEmptyData* GetMasterData();
private:
    virtual void Init();
#ifdef FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY
    // Row 0x00EF4320.
    virtual void Main()
    {
        TRetVoid _Fail_Val;
#ifdef FABLE_RETAIL_MEANBANDIT_PREDICATE_DTOR_CALLED
        // Opt-in (row 0x00EF4320), for a file that has the body of ~CIsThingAlive in sight.
        // Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object
        // the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in a small file it does not.
        {
            CIsThingAlive alive(Me);
            SetPredicate(alive);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#else
        SetPredicate(CIsThingAlive(Me));
#endif
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        for (;; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetAsHavingBoundHands(Me, true);
            while (!Game.IsHeroNaked()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.EntitySetAsHavingBoundHands(Me, false);
            Game.SetStealStealableItems(Me, true);
            Game.SetCombatNearbyBreakOffRange(Me, 0.0f);
            while (Game.IsHeroNaked()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.ResetStealStealableItems(Me);
            Game.ResetCombatNearbyBreakOffRange(Me);
        }
    }
    virtual void OnInterrupted();   // slot 6 of the table 0x012F6488, home 0x00EF42D0
#else
    virtual void Main();
#endif
};
class CPersonalScript_EmptyScript::CLeader : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CLeader(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CFollower : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CFollower(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CTestPos : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CTestPos(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
#ifdef FABLE_RETAIL_CTESTPOS_ONPERSIST
    virtual void OnPersist(CPersistContext&);   // opt-in: slot 4 of the class table 0x012F63D0, home 0x00EF5450 (Ego_r.pdb, FableWin.pdb)
#endif
};
class CPersonalScript_EmptyScript::COpinionMan : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
#ifdef FABLE_RETAIL_OPINION_MAN_PASS33
    // Inferred: FableWin register_scripts marks the constructor, Alloc and Main inline.
    COpinionMan(CPersonalScript_EmptyScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
        : CEntityScriptBase(parent_class.Game, thing), ParentClass(parent_class)
    {
        PMasterData = static_cast<CEmptyData*>(pmaster_data);
    }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
    {
        return CCountedPointer<CEntityScriptBase>(new COpinionMan(parent_class, pmaster_data, thing));
    }
#else
    COpinionMan(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
#endif
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
#ifdef FABLE_RETAIL_OPINION_MAN_PASS33
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        CScriptThing hero_guide = Game.GetThingWithScriptName("HeroGuideDude");
        SetPredicate(CIsThingConscious(Me) && CIsThingAlive(hero_guide));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        bool show_quest_cards = false;
        // The loop increment yields after each interaction.
        for (; true; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.SetHeroGuideToShowQuestCardsWhenSpokenTo(show_quest_cards);
            show_quest_cards = !show_quest_cards;
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        // FableWin retains this generated check after the loop.
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
#else
    virtual void Main();
#endif
};
class CPersonalScript_EmptyScript::CWalker : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CWalker(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CUndeadDude : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CUndeadDude(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CBeggar : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CBeggar(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CScrumpyCrate : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CScrumpyCrate(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CVillager : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
#ifdef FABLE_RETAIL_CVILLAGER_CRATE
    CScriptThing Crate;   // +0x1c (Ego_r.pdb CVillager, 0x28 bytes), set by Init 0x00EF49A0
#endif
public:
    CVillager(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CGhostDude : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CGhostDude(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CDoor : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CDoor(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
#ifndef FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY
class CPersonalScript_EmptyScript::CUndeadFellow : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CUndeadFellow(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
#endif
class CPersonalScript_EmptyScript::CStealthGuard : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CStealthGuard(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CGoalChest : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CGoalChest(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CTriggerCrate : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CTriggerCrate(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CKillMan : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CKillMan(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CBanditWalker : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
#ifdef FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31
    CBanditWalker(CPersonalScript_EmptyScript& parent,CScriptDataBase* data,const CScriptThing& thing)
        : CEntityScriptBase(parent.Game,thing),ParentClass(parent),PMasterData(static_cast<CEmptyData*>(data)) {}
    // Inferred: the donor's marked-inline script factory and retail's 145-byte allocation path agree.
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript& parent,
            CScriptDataBase* data, const CScriptThing& thing)
    {
        return CCountedPointer<CEntityScriptBase>(new CBanditWalker(parent, data, thing));
    }
    virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
    CBanditWalker(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#endif
    CEmptyData* GetMasterData();
private:
    virtual void Init();
#ifdef FABLE_RETAIL_BANDITWALKER_MAIN_PASS31
    virtual void Main()
{
    TRetVoid _Fail_Val;
    CScriptThing marker1 = Game.GetThingWithScriptName("BanditRoute1");
    CScriptThing marker2 = Game.GetThingWithScriptName("BanditRoute2");
    SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker1) && CIsThingAlive(marker2));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    seh_me.MoveToThing(marker1, 0.0f, ENTITY_MOVE_RUN, true, true, false, true);
    while (!IsActiveThreadTerminating()) {
        seh_me.FollowPreCalculatedRoute(marker1, ENTITY_MOVE_RUN, true, true);
        seh_me.FollowPreCalculatedRoute(marker2, ENTITY_MOVE_RUN, true, true);
        Game.NewScriptFrame();
    }
}
#else
    virtual void Main();
#endif
};
class CPersonalScript_EmptyScript::CCinemaMan : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
#ifdef FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31
    // Inferred: native Alloc at 00EF1F90 writes the parent Game, Me, ParentClass and PMasterData.
    CCinemaMan(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
        CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
        return CCountedPointer<CEntityScriptBase>(new CCinemaMan(parent, data, thing));
    }
    virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
    CCinemaMan(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#endif
    CEmptyData* GetMasterData();
private:
    virtual void Init();
#ifdef FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31
    // Inferred: FableWin register_scripts.obj marks Main inline at jonathan_test_scripts.hpp lines 845-893.
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        CScriptThing marker1 = Game.GetThingWithScriptName("CinemaMarker1");
        CScriptThing marker2 = Game.GetThingWithScriptName("CinemaMarker2");
        CScriptThing marker3 = Game.GetThingWithScriptName("CinemaMarker3");
        CScriptThing look_at1 = Game.GetThingWithScriptName("LookAtMe1");
        CScriptThing look_at2 = Game.GetThingWithScriptName("LookAtMe2");
        SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker1) && CIsThingAlive(marker2) && CIsThingAlive(marker3)
            && CIsThingAlive(look_at1) && CIsThingAlive(look_at2));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        CScriptGameResourceObjectScriptedThingBase seh_me;
        if (seh_me.IsValid())
            seh_me.Release();
        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        for (;; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (Me.MsgIsHitByAnyAggressiveSpecialAbilityFrom("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.AddScreenMessage("How very mean!", GROUP_SELECT_NONE);
            } else if (Me.MsgIsHitByAnyNonAggressiveSpecialAbilityFrom("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.AddScreenMessage("How very nice!", GROUP_SELECT_NONE);
            } else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_10", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_20", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_30", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_60", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_70", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_80", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_90", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_FATHER_INTRO_100", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
        }
    }
#else
    virtual void Main();
#endif
};
#ifdef FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY
// Row 0x00EF87D0. Behind CCinemaMan, as in Fable.exe: before it the compiler writes the shared predicate functions in another order and this Main has 983 bytes for 1003.
class CPersonalScript_EmptyScript::CUndeadFellow : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CUndeadFellow(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        CScriptThing marker4 = Game.GetThingWithScriptName("Marker4");
        CScriptThing marker5 = Game.GetThingWithScriptName("Marker5");
        SetPredicate(CIsThingAlive(Me) && CIsThingAlive(marker4) && CIsThingAlive(marker5));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CPersonalScript_EmptyScript, CScriptThing>(
                CCharString("ParentClass.") + CCharString("ChangeAlpha"), 0, &ParentClass, &CPersonalScript_EmptyScript::ChangeAlpha, Me), CCharString(""));
        CScriptGameResourceObjectScriptedThingBase object;
        if (object.IsValid()) object.Release();
        while (!Game.StartScriptingEntity(Me, object, (EScriptAIPriority)4)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        while (!IsActiveThreadTerminating()) {
            object.MoveToThing(marker4, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
            object.MoveToThing(marker5, 0.0f, (EScriptEntityMoveType)0, true, true, false, true);
            Game.NewScriptFrame();
        }
    }
};
#endif
class CPersonalScript_EmptyScript::CSwordChest : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CSwordChest(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CLookAtMe1 : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
#ifdef FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY
    CLookAtMe1(CPersonalScript_EmptyScript& parent, CScriptDataBase* data, const CScriptThing& thing)
        : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CEmptyData*>(data)) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#else
    CLookAtMe1(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
#endif
    CEmptyData* GetMasterData();
private:
    virtual void Init();
#ifdef FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY
    // Row 0x00EF5CB0.
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        CScriptThing walkTo = Game.GetThingWithScriptName("WalkToHere");
        SetPredicate(CIsThingAlive(Me) && CIsThingAlive(walkTo));
        Game.NewScriptFrame();
        do { if (IsActiveThreadTerminating()) return _Fail_Val.Return(); } while (0);
        CScriptThing crate = Game.GetThingWithScriptName("TriggerCrate");
        for (;;) {
            do { if (IsActiveThreadTerminating()) return _Fail_Val.Return(); } while (0);
            while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
                Game.NewScriptFrame();
                do { if (IsActiveThreadTerminating()) return _Fail_Val.Return(); } while (0);
            }
            if (IsActiveThreadTerminating()) {
                return _Fail_Val.Return();
            }
            Game.SetHeroAsWearing("OBJECT_HERO_NO_HAT");
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) {
                return _Fail_Val.Return();
            }
            Game.NewScriptFrame();
        }
    }
#else
    virtual void Main();
#endif
};
class CPersonalScript_EmptyScript::CTrappedMan : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CTrappedMan(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CWhispie : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CWhispie(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CCrate1 : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CCrate1(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CCrate2 : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CCrate2(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
class CPersonalScript_EmptyScript::CCrateDeathMarker : public CEntityScriptBase {
public:
    typedef CPersonalScript_EmptyScript TParentClass;
protected:
    CPersonalScript_EmptyScript& ParentClass;
    CEmptyData* PMasterData;
public:
    CCrateDeathMarker(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CPersonalScript_EmptyScript&,CScriptDataBase*,const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CEmptyData* GetMasterData();
private:
    virtual void Init();
    virtual void Main();
};
#endif // FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
}
FABLE_STATIC_ASSERT_AT(513, sizeof(NScript::CPersonalScript_EmptyScript)==0x4c);
FABLE_STATIC_ASSERT_AT(514, sizeof(NScript::CPersonalScript_EmptyScript::CArcherMan)==0x1c);
FABLE_STATIC_ASSERT_AT(515, sizeof(NScript::CPersonalScript_EmptyScript::CChatter2)==0x1c);
FABLE_STATIC_ASSERT_AT(516, sizeof(NScript::CPersonalScript_EmptyScript::CChatter1)==0x1c);
#endif
