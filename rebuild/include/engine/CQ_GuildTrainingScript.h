#ifndef FABLE_ENGINE_CQ_GUILDTRAININGSCRIPT_H
#define FABLE_ENGINE_CQ_GUILDTRAININGSCRIPT_H
// Original Ego_r TPI110ab/110ca. Native CWillDummy factory00d43360/vtable012ce364.
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_GuildTrainingScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain(); virtual void Main(); virtual void Init(); virtual void OnPersist(CPersistContext&);
    long GameState;
    bool SleepNeeded;
    bool ReachedPlatform;
    bool DomeCutsceneStart;
    long HeroWarnings;
    long CurrentBirdsKilled;
    long StartedTesting;
    bool StartedMeleeTesting;
    CTimer WillHelpTimer;
    bool FightFinished;
    bool DisplayBirdKilledMessage;
#ifdef FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_INIT
    // Retail opt-in (chunk 858): Init 0x00D3B3D0 (vtable 0x012CD458 slot 3) ends in a tail jump to 0x00D3B410, the landed
    //   Ego_r.pdb / FableWin.pdb ?GossipSetup@CQ_GuildTrainingScript@NScript@@QAEXXZ (public, non-virtual); declaration only.
    void GossipSetup();                                                  // 0x00D3B410
#endif
#ifdef FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
    // Retail opt-in (chunk 800): the members Main 0x00D3BC60 calls (Ego_r.pdb ?<Name>@CQ_GuildTrainingScript@NScript@@QAEXXZ, the
    //   CSpawnedFunc thread-name literals "RunTutorials" .. "KeepBookcaseExitRemoved" next to each member pointer) and the nested
    //   entity scripts its bindings allocate (Ego_r.pdb ?Alloc@<Class>@CQ_GuildTrainingScript@NScript@@SI..., binding-name literals);
    //   declarations only, no layout change (vtable 0x012CD458: 0 dtor 0x00D50650, 1 RegisterMain 0x00D3BB50, 2 Main 0x00D3BC60,
    //   3 Init 0x00D3B3D0, 4 OnPersist 0x00D3BC10).
    void RunArrivalCutscene();                                           // 0x00D44CB0
    void RunTutorials();                                                 // 0x00D45DD0
    void CheckFriendlyAttacks();                                         // 0x00D45060
    void KeepTabsOnWhisper();                                            // 0x00D3CBD0
    void WatchForSparrowKilled();                                        // 0x00D3C840
    void KeepBookcaseExitRemoved();                                      // 0x00D3C8F0
    class CAppleGirl;                                                    // Alloc 0x00D3D060
    class CApprenticeSpeedTest;                                          // Alloc 0x00D3E1F0
    class CSpeedFriend;                                                  // Alloc 0x00D407C0
    class CRaceMarker;                                                   // Alloc 0x00D409E0
    class CMeleeApprentice;                                              // Alloc 0x00D40C10
    class CCombatApprentice;                                             // Alloc 0x00D41A30
    class CSkillApprentice;                                              // Alloc 0x00D41B10
    class CWillApprentice;                                               // Alloc 0x00D43280
    class CHeroBed;                                                      // Alloc 0x00D40B30
    class CSkillTarget;                                                  // Alloc 0x00D41BF0
    class CBirdKiller;                                                   // Alloc 0x00D42F40
    class CKillBird;                                                     // Alloc 0x00D43040
    class CPreMeleeMaze;                                                 // Alloc 0x00D43CD0
#endif
#ifdef FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS
    // Retail opt-in (T1B12): the cutscene members RunTutorials 0x00D45DD0 calls directly (mov ecx,esi; call; landed rows); Ego_r.pdb and
    //   FableWin.pdb ?<Name>@CQ_GuildTrainingScript@NScript@@QAEXXZ (public, non-virtual); declarations only, no layout change.
    void RunSaveXPCutscene();                                            // 0x00D496F0
    void RunSaveXPCutscene2();                                           // 0x00D49A20
    void RunCeremonyCutscene();                                          // 0x00D49D50
#endif
    class CWillDummy : public CEntityScriptBase {
    public: virtual CScriptBase* GetParentScript() const;
#ifdef FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D43360 (chunk 800)
#endif
    protected: CQ_GuildTrainingScript& ParentClass; CQ_SunnyvaleMasterData* PMasterData;
    private: virtual void Main(); virtual void Init(); virtual void OnPredicateFail();
    };
};
}
FABLE_STATIC_ASSERT_AT(65, sizeof(NScript::CQ_GuildTrainingScript)==0x68);
FABLE_STATIC_ASSERT_AT(66, sizeof(NScript::CQ_GuildTrainingScript::CWillDummy)==0x1c);
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_ENTITIES) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (chunk 805): two entity scripts (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the nested declarations).
// Ego_r.pdb layouts (struct_layouts_egor.tsv; entity offsets equal retail's, CEntityScriptBase 0x14 in both): CAppleGirl 40 bytes
// (AppleMode +0x1c, CurrentApples +0x20, ChildAppleMode +0x24, HaveChatted +0x25), CSkillTarget 40 bytes (Speed +0x1c,
// DummyNumber +0x20, DummyWorth +0x24); the landed Allocs 0x00D3D060 / 0x00D41BF0 allocate 0x28. Entity vtables 0x012CD7E8
// (CAppleGirl: 0 scalar deleting dtor 0x00D3D130, 1 Main 0x00D3D150, 2 Init 0x00D3D110, 3 GetParentScript 0x00D3D100) and
// 0x012CE0CC (CSkillTarget: 0 0x00D41CE0, 1 Main 0x00D41D00, 2 Init 0x00D41CA0, 3 GetParentScript 0x00D41C90); Main / Init are
// private (PDB ?Main@<Class>@CQ_GuildTrainingScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_GuildTrainingScript::CAppleGirl : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D3D060
    virtual CScriptBase* GetParentScript() const;                        // 0x00D3D100
private:
    virtual void Main();                                                 // 0x00D3D150
    virtual void Init();                                                 // 0x00D3D110
protected:
    CQ_GuildTrainingScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long AppleMode;                                                      // +0x1c
    long CurrentApples;                                                  // +0x20
    bool ChildAppleMode;                                                 // +0x24
    bool HaveChatted;                                                    // +0x25
};
class CQ_GuildTrainingScript::CSkillTarget : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D41BF0
    virtual CScriptBase* GetParentScript() const;                        // 0x00D41C90
private:
    virtual void Main();                                                 // 0x00D41D00
    virtual void Init();                                                 // 0x00D41CA0
protected:
    CQ_GuildTrainingScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long Speed;                                                          // +0x1c
    long DummyNumber;                                                    // +0x20
    long DummyWorth;                                                     // +0x24
};
}
FABLE_STATIC_ASSERT_AT(106, sizeof(NScript::CQ_GuildTrainingScript::CAppleGirl) == 0x28);
FABLE_STATIC_ASSERT_AT(107, sizeof(NScript::CQ_GuildTrainingScript::CSkillTarget) == 0x28);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MELEEAPPRENTICE) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (chunk 842): the melee apprentice entity script (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the nested
// declaration). Ego_r.pdb layout (struct_layouts_egor.tsv; entity offsets equal retail's): CMeleeApprentice 40 bytes, ParentClass
// +0x14, PMasterData +0x18, WaitingForFight +0x1c, BadHit +0x20, WillWoodsChatDone +0x24; the landed Alloc 0x00D40C10 allocates 0x28.
// Entity vtable 0x012CDF7C: 0 scalar deleting dtor 0x00D40CD0, 1 Main 0x00D40CF0, 2 Init 0x00D40CC0, 3 GetParentScript 0x00D40CB0,
// 4-6 the CEntityScriptBase defaults (dw dump); Main / Init private (PDB ?Main@CMeleeApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_GuildTrainingScript::CMeleeApprentice : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D40C10
    virtual CScriptBase* GetParentScript() const;                        // 0x00D40CB0
private:
    virtual void Main();                                                 // 0x00D40CF0
    virtual void Init();                                                 // 0x00D40CC0
protected:
    CQ_GuildTrainingScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool WaitingForFight;                                                // +0x1c
    long BadHit;                                                         // +0x20
    bool WillWoodsChatDone;                                              // +0x24
};
}
FABLE_STATIC_ASSERT_AT(131, sizeof(NScript::CQ_GuildTrainingScript::CMeleeApprentice) == 0x28);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_KILLBIRD) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (chunk Q10, row 0x00D43190 CKillBird::Main): the kill-bird entity script (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for
// the nested declaration). Ego_r.pdb layout (struct_layouts_egor.tsv CKillBird, 28 bytes; entity offsets equal retail's): ParentClass
// +0x14, PMasterData +0x18. Registration "KillBird" at 0x00D3C493 in Main 0x00D3BC60, Alloc 0x00D43040; entity vtable 0x012CE32C:
// 0 scalar deleting dtor 0x00D43170, 1 Main 0x00D43190, 2 Init 0x00D430F0, 5 OnPredicateFail 0x00D43120 (Ego_r.pdb
// ?Main@CKillBird@CQ_GuildTrainingScript@NScript@@EAEXXZ, ?Init@..@EAEXXZ, ?OnPredicateFail@..@EAEXXZ: private).
namespace NScript {
class CQ_GuildTrainingScript::CKillBird : public CEntityScriptBase {
private:
    virtual void Main();                                                 // 0x00D43190
    virtual void Init();                                                 // 0x00D430F0
    virtual void OnPredicateFail();                                      // 0x00D43120
protected:
    CQ_GuildTrainingScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(150, sizeof(NScript::CQ_GuildTrainingScript::CKillBird) == 0x1c);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_BIRDKILLER) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (MC2_BKL_1, row 0x00D4DEA0 CBirdKiller::Main): the bird-killer entity script (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
// for the nested declaration). Ego_r.pdb layout (struct_layouts_egor.tsv CBirdKiller, 40 bytes = the landed Alloc 0x00D42F40 new size):
// ParentClass +0x14 (pointer), PMasterData +0x18, BirdMode +0x1c, HaveChatted +0x20, CurrentBirds +0x24 (the landed Init 0x00D42FF0 clears
// the last three). Entity vtable 0x012CE310: 0 scalar deleting dtor 0x00D43020, 1 Main 0x00D4DEA0, 2 Init 0x00D42FF0, 3 GetParentScript
// 0x00D42FE0, 5 OnPredicateFail 0x00D43010 (Ego_r.pdb ?Main@CBirdKiller@CQ_GuildTrainingScript@NScript@@EAEXXZ: private). Declarations only.
namespace NScript {
class CQ_GuildTrainingScript::CBirdKiller : public CEntityScriptBase {
private:
    virtual void Main();                                                 // 0x00D4DEA0
    virtual void Init();                                                 // 0x00D42FF0
    virtual void OnPredicateFail();                                      // 0x00D43010
protected:
    CQ_GuildTrainingScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long BirdMode;                                                       // +0x1c
    bool HaveChatted;                                                    // +0x20
    long CurrentBirds;                                                   // +0x24
};
}
FABLE_STATIC_ASSERT_AT(179, sizeof(NScript::CQ_GuildTrainingScript::CBirdKiller) == 0x28);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SPEEDTEST) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (chunk 816): CApprenticeSpeedTest, Ego_r.pdb layout (struct_layouts_egor.tsv, 32 bytes: ParentClass +0x14,
// PMasterData +0x18, RaceMode +0x1c; the landed Alloc 0x00D3E1F0 allocates 0x20). Entity vtable 0x012CDA40: 0 scalar deleting dtor
// 0x00D3E2C0, 1 Main 0x00D3E2E0, 2 Init 0x00D3E2A0, 3 GetParentScript 0x00D3E290, 5 OnPredicateFail 0x00D3E2B0 (Ego_r.pdb / FableWin.pdb
// ?Main@CApprenticeSpeedTest@CQ_GuildTrainingScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_GuildTrainingScript::CApprenticeSpeedTest : public CEntityScriptBase {
public:
    typedef CQ_GuildTrainingScript TParentClass;
    CApprenticeSpeedTest(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&);
    CQ_SunnyvaleMasterData* GetMasterData();
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D3E1F0
    virtual CScriptBase* GetParentScript() const;                        // 0x00D3E290
private:
    virtual void Main();                                                 // 0x00D3E2E0
    virtual void Init();                                                 // 0x00D3E2A0
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();                                      // 0x00D3E2B0
protected:
    CQ_GuildTrainingScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    long RaceMode;                                                       // +0x1c
};
}
FABLE_STATIC_ASSERT_AT(177, sizeof(NScript::CQ_GuildTrainingScript::CApprenticeSpeedTest) == 0x20);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_COMBATAPPRENTICE) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (wfD3, row 0x00D4A270): the combat apprentice entity script (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the
// nested declaration). Ego_r.pdb layout (struct_layouts_egor.tsv; entity offsets equal retail's): CCombatApprentice 36 bytes,
// ParentClass +0x14, PMasterData +0x18, WaitingForFight +0x1c, BadHit +0x20; the landed Alloc 0x00D41A30 allocates 0x24 and the
// landed Init 0x00D41AE0 stores WaitingForFight = true. Entity vtable 0x012CE094: 0 scalar deleting dtor 0x00D41AF0, 1 Main
// 0x00D4A270, 2 Init 0x00D41AE0, 3 GetParentScript 0x00D41AD0, 4-6 the CEntityScriptBase defaults (dw dump); Main / Init private
// (Ego_r.pdb / FableWin.pdb ?Main@CCombatApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_GuildTrainingScript::CCombatApprentice : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D41A30
    virtual CScriptBase* GetParentScript() const;                        // 0x00D41AD0
private:
    virtual void Main();                                                 // 0x00D4A270
    virtual void Init();                                                 // 0x00D41AE0
protected:
    CQ_GuildTrainingScript& ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool WaitingForFight;                                                // +0x1c
    long BadHit;                                                         // +0x20
};
}
FABLE_STATIC_ASSERT_AT(201, sizeof(NScript::CQ_GuildTrainingScript::CCombatApprentice) == 0x24);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_WILLAPPRENTICE) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (MC2_WA_1, row 0x00D4EFE0 CWillApprentice::Main): the will apprentice entity script (needs
// FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the nested declaration). Ego_r.pdb layout (struct_layouts_egor.tsv CWillApprentice,
// 28 bytes = the landed Alloc 0x00D43280 new size): ParentClass +0x14 (pointer), PMasterData +0x18. Entity vtable 0x012CE348: 0 scalar
// deleting dtor 0x00D43340, 1 Main 0x00D4EFE0, 2 Init 0x00D43330, 3 GetParentScript 0x00D43320, 4-6 the CEntityScriptBase defaults
// (Ego_r.pdb / FableWin.pdb ?Main@CWillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ: private). Declarations only.
namespace NScript {
class CQ_GuildTrainingScript::CWillApprentice : public CEntityScriptBase {
private:
    virtual void Main();                                                 // 0x00D4EFE0
    virtual void Init();                                                 // 0x00D43330
protected:
    CQ_GuildTrainingScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(248, sizeof(NScript::CQ_GuildTrainingScript::CWillApprentice) == 0x1c);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SKILLAPPRENTICE) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Retail opt-in (MC2_SA_1, row 0x00D4C720 CSkillApprentice::Main): the skill apprentice entity script (needs
// FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the nested declaration). Ego_r.pdb layout (struct_layouts_egor.tsv CSkillApprentice,
// 32 bytes = the landed Alloc 0x00D41B10 new size): ParentClass +0x14 (pointer), PMasterData +0x18, PlayerNotWarned +0x1c. Entity vtable
// 0x012CE0B0 (stored by the Alloc): 0 scalar deleting dtor 0x00D41BD0, 1 Main 0x00D4C720, 2 Init 0x00D41BC0, 3 GetParentScript
// 0x00D41BB0, 4-6 the CEntityScriptBase defaults (Ego_r.pdb / FableWin.pdb ?Main@CSkillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ:
// private). Declarations only.
namespace NScript {
class CQ_GuildTrainingScript::CSkillApprentice : public CEntityScriptBase {
private:
    virtual void Main();                                                 // 0x00D4C720
    virtual void Init();                                                 // 0x00D41BC0
protected:
    CQ_GuildTrainingScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool PlayerNotWarned;                                                // +0x1c
};
}
FABLE_STATIC_ASSERT_AT(268, sizeof(NScript::CQ_GuildTrainingScript::CSkillApprentice) == 0x20);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SPEEDFRIEND) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// NF186 opt-in (q4863, ??_G 0x00D40890): the speed-friend entity script (needs FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN for the nested
// declaration). Ego_r.pdb layout (struct_layouts_egor.tsv CSpeedFriend, 28 bytes; entity offsets equal retail's): ParentClass +0x14,
// PMasterData +0x18. Entity vtable 0x012CDF28 (read from retail .rdata): 0 scalar deleting dtor 0x00D40890, 1 Main 0x00D408B0, 2 Init
// 0x00D40870, 3 GetParentScript 0x00D40860, 4 / 6 the CEntityScriptBase defaults 0x00CDEBC0 / 0x00CDEBE0, 5 OnPredicateFail 0x00D40880;
// Alloc 0x00D407C0. Names: Ego_r.pdb ?Alloc / ?Main@CSpeedFriend@CQ_GuildTrainingScript@NScript@@, FableWin.pdb ??0 (QAE@AAV12@PAVCScriptDataBase@@
// ABVCScriptThing@@@Z), GetParentScript (UBE), Init / Main / OnPredicateFail (EAEXXZ, private). Declarations only.
namespace NScript {
class CQ_GuildTrainingScript::CSpeedFriend : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&); // 0x00D407C0
    CSpeedFriend(CQ_GuildTrainingScript& parent, CScriptDataBase* data, const CScriptThing& me);
    virtual CScriptBase* GetParentScript() const;                        // 0x00D40860
private:
    virtual void Main();                                                 // 0x00D408B0
    virtual void Init();                                                 // 0x00D40870
    virtual void OnPredicateFail();                                      // 0x00D40880
protected:
    CQ_GuildTrainingScript* ParentClass;                                 // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(225, sizeof(NScript::CQ_GuildTrainingScript::CSpeedFriend) == 0x1c);
#endif
#if defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_PREMELEEMAZE) && defined(FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN)
// Pass 28 0x00D43DB0. Ego_r and FableWin prove the private virtual Main and the two-member layout.
namespace NScript {
class CQ_GuildTrainingScript::CPreMeleeMaze : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_GuildTrainingScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
    CQ_SunnyvaleMasterData* GetMasterData();
protected:
    CQ_GuildTrainingScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
};
}
FABLE_STATIC_ASSERT_AT(243, sizeof(NScript::CQ_GuildTrainingScript::CPreMeleeMaze) == 0x1c);
#endif
#endif
