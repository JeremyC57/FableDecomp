#ifndef FABLE_ENGINE_CV_ASSASSINATTACKSSCRIPT_H
#define FABLE_ENGINE_CV_ASSASSINATTACKSSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
// Original PDB owner and nested classes; native owner0xb8, RegionInfo58, RegionKillCountsa8.
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_AssassinAttacksScript:public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum AA_LocationIdentifier {
        AA_LocationHookCoast=0,
        AA_LocationDesertedFarm=1,
        AA_LocationWitchwood=2,
        AA_LocationKnotholeGlade=3,
        AA_LocationPrisonPath=4,
        AA_LocationMax=5
    };
    struct RegionData { CCharString name;long count,max;bool assassinActive; };
    CV_AssassinAttacksScript(CScriptDataBase*,CGameScriptInterfaceBase&);
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
#ifdef FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_DEATH_WATCH_PASS32
    void WatchForAssassinDead(CScriptThing assassin); // 00E39140
#endif
    void InitialiseRegionSpecificInfo();
#ifdef FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_WATCHFORQUESTCOMPLETE
    // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?WatchForQuestComplete@CV_AssassinAttacksScript@NScript@@QAEXXZ. Declaration only.
    void WatchForQuestComplete();                                         // 0x00E39650
#endif
#ifdef FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_GETREGIONIDFORREGION
    // Opt-in (p25B, row 0x00E37E40): Ego_r.pdb ?GetRegionIdForRegion@CV_AssassinAttacksScript@NScript@@QAE?AW4AA_LocationIdentifier@12@VCCharString@@@Z
    // (by-value CCharString; Ego_d proc NScript::CV_AssassinAttacksScript::GetRegionIdForRegion), retail 0x00E38290 (landed).
    AA_LocationIdentifier GetRegionIdForRegion(CCharString);
#endif
    AA_LocationIdentifier RegionIndex;
    long AssassinObjectCount;
    bool Activated;
    CCharString RegionOfMostRecentKill;
    RegionData RegionInfo[AA_LocationMax];
    std::vector<long> RegionKillCounts;
    bool QuestComplete,RewardsGiven,GivenQuestCard;
    class CM_AssassinTrigger:public CEntityScriptBase {
    protected:
        CV_AssassinAttacksScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    public:
        CM_AssassinTrigger(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript()const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        CCharString regionName;
        AA_LocationIdentifier regionId;
        virtual void Init();
        virtual void Main();
    };
    class CAttackingAssassin:public CEntityScriptBase {
    protected:
        CV_AssassinAttacksScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    public:
        CAttackingAssassin(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript()const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        bool Screamed;
        virtual void Init();
        virtual void Main();
    };
    class CChestHidingAssassin:public CEntityScriptBase {
    protected:
        CV_AssassinAttacksScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    public:
        CChestHidingAssassin(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript()const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        bool Screamed;
        virtual void Init();
        virtual void Main();
    };
    class CAssassinChest:public CEntityScriptBase {
    protected:
        CV_AssassinAttacksScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    public:
        CAssassinChest(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_AssassinAttacksScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript()const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        virtual void Init();
        virtual void Main();
    };
#ifdef FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00E39850 NScript::CV_AssassinAttacksScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // script factory ?Alloc@CV_AssassinAttacksScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    // (Ego_r.pdb + FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Its
    // constructor 0x00E376D0 ??0CV_AssassinAttacksScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (FableWin.pdb,
    // one PDB) is declared above. In-class Alloc body only, no layout change.
public:
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CV_AssassinAttacksScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(92, sizeof(NScript::CV_AssassinAttacksScript)==0xb8);
#endif
