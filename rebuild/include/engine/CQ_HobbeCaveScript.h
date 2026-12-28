#ifndef FABLE_ENGINE_CQ_HOBBECAVESCRIPT_H
#define FABLE_ENGINE_CQ_HOBBECAVESCRIPT_H
// Retail opt-in (chunk 788): NScript::CQ_HobbeCaveScript, new header (no includer before chunk 788).
// Layout: Ego_r.pdb CQ_HobbeCaveScript (struct_layouts_egor.tsv, 140 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48; no STLport container in the class): bools +0x48..+0x50, CTimer BanditComment +0x54 (the Alloc's
// destructor 0x00D99E10 runs ~CTimer on this+0x54), GotTreasure +0x58 .. WaitForJamesReleased +0x74, sizeof 0x78. Checked against
// retail: Main 0x00D8DD10 reads SavedBeforeCaves +0x49, QuestStartScreened +0x69, sets ReachedHobbeCave +0x6a; the landed
// WatchForTermination 0x00D8E990 reads MissionSucceeded +0x4b, MissionFailed +0x4c, ReasonForFailure +0x70.
// Retail methods: Init 0x00D8D640 (slot 3), Main 0x00D8DD10 (slot 2 of the script vtable 0x012D5540, which the "Q_HobbeCave"
// Alloc 0x00D99DC0 stores); the four threads Main spawns under their thread-name literals (Ego_r.pdb
// ?<Name>@CQ_HobbeCaveScript@NScript@@QAEXXZ): RescuedBandit 0x00D91740, WatchForTermination 0x00D8E990, WatchForHavingKey
// 0x00D8EE50, WatchForGrannysRegion 0x00D8F040.
// Nested entity scripts: the fifteen classes Main binds (Ego_r.pdb ??0<Class>@CQ_HobbeCaveScript@NScript@@...; the binding-name
// literal is the class name less its `C`), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, the one CLevelScriptBase instance in the Ego_r.pdb name set.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_HobbeCaveScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HobbeCaveScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_HOBBE_BANDIT_COMMENT_PASS27
    // FableWin 037C1010 and the retail quest Alloc.
    CQ_HobbeCaveScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();                                         // 0x00D8DC00 (slot 1)
    virtual void Main();                                                 // 0x00D8DD10 (slot 2)
    virtual void Init();                                                 // 0x00D8D640 (slot 3)
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_ONPERSIST
    // Retail opt-in (chunk 858): slot 4 of the script vtable 0x012D5540 is 0x00D8DCC0 (.rdata ref 0x012D5550), Ego_r.pdb /
    //   FableWin.pdb ?OnPersist@CQ_HobbeCaveScript@NScript@@UAEXAAVCPersistContext@@@Z (overrides CScriptBase slot 4; no layout change).
    virtual void OnPersist(CPersistContext&);                            // 0x00D8DCC0 (slot 4)
#endif
    void RescuedBandit();                                                // 0x00D91740
    void WatchForTermination();                                          // 0x00D8E990
    void WatchForHavingKey();                                            // 0x00D8EE50
    void WatchForGrannysRegion();                                        // 0x00D8F040
    void CheckIfGotTreasure();
    void CheckJamesKilled(CScriptThing);
    bool MakeBanditComment(const CCharString&, const CScriptThing&);
    bool DoneIntro;                                                      // +0x48
    bool SavedBeforeCaves;                                               // +0x49
    bool BratInCutscene;                                                 // +0x4a
    bool MissionSucceeded;                                               // +0x4b
    bool MissionFailed;                                                  // +0x4c
    bool AlarmTriggered;                                                 // +0x4d
    bool KilledSideRoomHobbes;                                           // +0x4e
    bool ReleaseBrat;                                                    // +0x4f
    bool BratReturned;                                                   // +0x50
    CTimer BanditComment;                                                // +0x54
    long GotTreasure;                                                    // +0x58
    long BanditHitCount;                                                 // +0x5c
    bool KingGruntedOrders;                                              // +0x60
    long HobbesToSpawn;                                                  // +0x64
    bool InCutscene;                                                     // +0x68
    bool QuestStartScreened;                                             // +0x69
    bool ReachedHobbeCave;                                               // +0x6a
    bool HobbesCloseby;                                                  // +0x6b
    bool NymphAngry;                                                     // +0x6c
    long ReasonForFailure;                                               // +0x70
    long WaitForJamesReleased;                                           // +0x74
    class CHobbeSpawn;                                                   // Alloc 0x00D8F310
    class CHobbeTorrent;                                                 // Alloc 0x00D8F3F0
    class CHobbeRoaming;                                                 // Alloc 0x00D8F4F0
    class CHobbeLeader;                                                  // Alloc 0x00D8F950
    class CHobbeLarder;                                                  // Alloc 0x00D8F5E0
    class CGranny;                                                       // Alloc 0x00D8FC70
    class CNymph;                                                        // Alloc 0x00D8FE30
    class CJames;                                                        // Alloc 0x00D8FFA0
    class CJamesCommentMarker;                                           // Alloc 0x00D906D0
    class CJamesCommentMarkerAdv;                                        // Alloc 0x00D90A50
    class CBanditCommentMarker;                                          // Alloc 0x00D901B0
#ifdef FABLE_RETAIL_HOBBE_BANDIT_COMMENT_PASS27
    // Both donor layouts, original private Main and the retail slot 1.
    class CBanditCommentMarker : public CEntityScriptBase {
    public:
        // FableWin 037D54D0 and 037D5520; the constructor is inlined at 00D901B0.
        CBanditCommentMarker(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Init();
        virtual void Main();
    protected:
        CQ_HobbeCaveScript* ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    };
    FABLE_STATIC_ASSERT(sizeof(CBanditCommentMarker) == 0x1c);
#endif
    class CBanditSacrifice;                                              // Alloc 0x00D90E90
    class CBanditInRoomSample;                                           // Alloc 0x00D90FF0
    class CCheckTheSilverKeyChest;                                       // Alloc 0x00D91250
    class CInvisibleCage;                                                // Alloc 0x00D91470
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CBANDITSACRIFICE_MAIN
    // Retail opt-in (chunk 815, CBanditSacrifice::Main 0x00D973D0): Ego_r.pdb CBanditSacrifice (60 bytes, struct_layouts_egor.tsv):
    // CEntityScriptBase (0x14), ParentClass +0x14, PMasterData +0x18, CurrentAIState +0x1c, PreviousAIState +0x20, BanditHealthID
    // +0x24, ImprisonedFX +0x28, MadeMainChamberHobbesComment +0x34, FollowingCommentsSaid +0x38 -- the offsets Main reads. Entity
    // vtable 0x012D5A94 (stored by Alloc 0x00D90E90): 0 scalar deleting dtor 0x00D91580, 1 Main 0x00D973D0, 2 Init 0x00D90F40,
    // 3 GetParentScript 0x00D90F30, 5 OnPredicateFail 0x00D90FA0. Spellings: Ego_r.pdb / FableWin.pdb
    // ?<Name>@CBanditSacrifice@CQ_HobbeCaveScript@NScript@@ (Alloc SI, Main / Init / OnPredicateFail EAE, GetParentScript UBE).
    class CBanditSacrifice : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&); // 0x00D90E90
        virtual CScriptBase* GetParentScript() const;                    // 0x00D90F30
    private:
        virtual void Main();                                             // 0x00D973D0
        virtual void Init();                                             // 0x00D90F40
        virtual void OnPredicateFail();                                  // 0x00D90FA0
    protected:
        CQ_HobbeCaveScript& ParentClass;                                 // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        long CurrentAIState;                                             // +0x1c
        long PreviousAIState;                                            // +0x20
        long BanditHealthID;                                             // +0x24
        CScriptThing ImprisonedFX;                                       // +0x28
        bool MadeMainChamberHobbesComment;                               // +0x34
        long FollowingCommentsSaid;                                      // +0x38
    };
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBESPAWN_MAIN
    // Retail opt-in (chunk 2006, CHobbeSpawn::Main 0x00D91E00): Ego_r.pdb CHobbeSpawn (32 bytes, struct_layouts_egor.tsv):
    // CEntityScriptBase (0x14), ParentClass +0x14, PMasterData +0x18, NumberToGenerate +0x1c (Main reads and decrements it).
    // Spellings: Ego_r.pdb / FableWin.pdb ?<Name>@CHobbeSpawn@CQ_HobbeCaveScript@NScript@@ (Alloc SI 0x00D8F310, Main / Init EAE,
    // GetParentScript UBE).
    class CHobbeSpawn : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&); // 0x00D8F310
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();                                             // 0x00D91E00
        virtual void Init();
    protected:
        CQ_HobbeCaveScript& ParentClass;                                 // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        long NumberToGenerate;                                           // +0x1c
    };
#endif
};
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_HOBBEROAMING
// Retail opt-in (chunk Q12, row 0x00D91960): the nested entity script CHobbeRoaming (Ego_r.pdb, 28 bytes: CEntityScriptBase 0x14,
// ParentClass +0x14 `CQ_HobbeCaveScript *`, PMasterData +0x18 `CQ_SunnyvaleMasterData *`; the entity offsets equal retail's). Names:
// Ego_r.pdb / FableWin.pdb ?Main@CHobbeRoaming@CQ_HobbeCaveScript@NScript@@EAEXXZ (private), ?Init@..@@EAEXXZ, ?OnPredicateFail@..@@EAEXXZ,
// ?GetParentScript@..@@UBEPAVCScriptBase@@XZ, ?Alloc@..@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// (Alloc 0x00D8F4F0). Declarations only.
class CQ_HobbeCaveScript::CHobbeRoaming : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_HOBBEROAMING_CTOR
    // Opt-in (row 0x00D8F4F0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CHobbeRoaming@CQ_HobbeCaveScript@NScript@@.
public:
    CHobbeRoaming(CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D8F4F0
#endif
public:
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();                                                 // 0x00D91960 (slot 1)
    virtual void Init();
    virtual void OnPredicateFail();
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBETORRENT
// Retail opt-in (chunk 2046): the entity script CHobbeTorrent (Ego_r.pdb CHobbeTorrent, 32 bytes: ParentClass +0x14 (pointer),
//   PMasterData +0x18, NumberToGenerate +0x1C; retail vtable 0x012D5960 stored by the landed Alloc 0x00D8F3F0: slot 1 Main
//   0x00D92380, slot 4 OnPersist 0x00D91930). Method spellings: Ego_r.pdb / FableWin.pdb ?<Name>@CHobbeTorrent@CQ_HobbeCaveScript@NScript@@.
class CQ_HobbeCaveScript::CHobbeTorrent : public CEntityScriptBase {
public:
    CHobbeTorrent(CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
    {
        PMasterData = (CQ_SunnyvaleMasterData*)data;
    }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D8F3F0
    virtual CScriptBase* GetParentScript() const;                        // slot 3
private:
    virtual void Init();                                                 // slot 2
    virtual void Main();                                                 // slot 1  0x00D92380
    virtual void OnPersist(CPersistContext&);                            // slot 4  0x00D91930
public:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long NumberToGenerate;                                               // +0x1C
};
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CGRANNY_MAIN
// Retail opt-in (MC2_GR_1, row 0x00D92940 CGranny::Main): Ego_r.pdb CGranny (40 bytes = the landed Alloc 0x00D8FC70 new size):
//   ParentClass +0x14 (pointer), PMasterData +0x18, IntroducedMyself +0x1C, TimesTalkedTo +0x20, WaitingOutside +0x24. Retail vtable
//   0x012D59E8 stored by the Alloc: 0 scalar deleting dtor 0x00D8FD70, 1 Main 0x00D92940, 2 Init 0x00D8FD90, 3 GetParentScript 0x00D8FD10,
//   4 OnPersist 0x00D91DA0, 5 OnPredicateFail 0x00D8FD20 (Ego_r.pdb ?Main@CGranny@CQ_HobbeCaveScript@NScript@@EAEXXZ: private).
//   Declarations only.
class CQ_HobbeCaveScript::CGranny : public CEntityScriptBase {
private:
    virtual void Main();                                                 // slot 1  0x00D92940
    virtual void Init();                                                 // slot 2  0x00D8FD90
    virtual void OnPersist(CPersistContext&);                            // slot 4  0x00D91DA0
    virtual void OnPredicateFail();                                      // slot 5  0x00D8FD20
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool IntroducedMyself;                                               // +0x1C
    long TimesTalkedTo;                                                  // +0x20
    bool WaitingOutside;                                                 // +0x24
};
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN
// Retail opt-in (MC2_NY_1, row 0x00D93C30 CNymph::Main): Ego_r.pdb CNymph (32 bytes = the landed Alloc 0x00D8FE30 new size):
//   ParentClass +0x14 (pointer), PMasterData +0x18, AttackWarning +0x1C. Retail vtable 0x012D5A00 stored by the Alloc: 0 scalar deleting
//   dtor 0x00D8FF80, 1 Main 0x00D93C30, 2 Init 0x00D8FEE0, 3 GetParentScript 0x00D8FED0, 4 CEntityScriptBase::OnPersist 0x00CDEBC0,
//   5 OnPredicateFail 0x00D8FEF0 (Ego_r.pdb / FableWin.pdb ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ: private). Declarations only.
class CQ_HobbeCaveScript::CNymph : public CEntityScriptBase {
private:
    virtual void Main();                                                 // slot 1  0x00D93C30
    virtual void Init();                                                 // slot 2  0x00D8FEE0
    virtual void OnPredicateFail();                                      // slot 5  0x00D8FEF0
public:
    CQ_SunnyvaleMasterData* GetMasterData() { return PMasterData; }      // FableWin.pdb 0x037CBE30 (inline in retail)
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool AttackWarning;                                                  // +0x1C
};
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN
// Retail opt-in (MCH_JAMES_1, row 0x00D95910 CJames::Main): Ego_r.pdb CJames (40 bytes = the retail Alloc 0x00D8FFA0 new size):
//   ParentClass +0x14 (pointer), PMasterData +0x18, JamesHealthID +0x1C, ShoutForHelp +0x20 (CTimer, constructed in the Alloc at
//   0x00D8FFDC), ReachedGrannysHouse +0x24. Retail vtable 0x012D5A1C stored by the Alloc: 0 scalar deleting dtor 0x00D900B0, 1 Main
//   0x00D95910, 2 Init 0x00D900E0, 3 GetParentScript 0x00D90040, 4 CEntityScriptBase::OnPersist 0x00CDEBC0, 5 OnPredicateFail
//   0x00D90050 (Ego_r.pdb / FableWin.pdb ?Main@CJames@CQ_HobbeCaveScript@NScript@@EAEXXZ: private). Declarations only.
class CQ_HobbeCaveScript::CJames : public CEntityScriptBase {
private:
    virtual void Main();                                                 // slot 1  0x00D95910
    virtual void Init();                                                 // slot 2  0x00D900E0
    virtual void OnPredicateFail();                                      // slot 5  0x00D90050
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long JamesHealthID;                                                  // +0x1C
    CTimer ShoutForHelp;                                                 // +0x20
    bool ReachedGrannysHouse;                                            // +0x24
};
#endif
}
FABLE_STATIC_ASSERT_AT(170, sizeof(NScript::CQ_HobbeCaveScript) == 0x78);
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_HOBBEROAMING
FABLE_STATIC_ASSERT_AT(172, sizeof(NScript::CQ_HobbeCaveScript::CHobbeRoaming) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CBANDITSACRIFICE_MAIN
FABLE_STATIC_ASSERT_AT(175, sizeof(NScript::CQ_HobbeCaveScript::CBanditSacrifice) == 0x3c);
#endif

#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBESPAWN_MAIN
FABLE_STATIC_ASSERT_AT(179, sizeof(NScript::CQ_HobbeCaveScript::CHobbeSpawn) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CGRANNY_MAIN
FABLE_STATIC_ASSERT_AT(182, sizeof(NScript::CQ_HobbeCaveScript::CGranny) == 0x28);
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN
FABLE_STATIC_ASSERT_AT(244, sizeof(NScript::CQ_HobbeCaveScript::CNymph) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMES_MAIN
FABLE_STATIC_ASSERT_AT(245, sizeof(NScript::CQ_HobbeCaveScript::CJames) == 0x28);
#endif

#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CHobbeLarder, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CHobbeLarder@CQ_HobbeCaveScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_HobbeCaveScript::CHobbeLarder : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER_CTOR
    // Opt-in (row 0x00D8F5E0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CHobbeLarder@CQ_HobbeCaveScript@NScript@@.
public:
    CHobbeLarder(CQ_HobbeCaveScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D8F5E0
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_HobbeCaveScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(289, sizeof(NScript::CQ_HobbeCaveScript::CHobbeLarder) == 0x1c);
#endif // FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CHOBBELARDER
#ifdef FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMESCOMMENTMARKERS
// Opt-in (kit C_LASTTABLES_1, rows 0x00D907B0 and 0x00D90B30): the nested entity scripts CJamesCommentMarker and CJamesCommentMarkerAdv, 28 bytes each
// (Ego_r.pdb: ParentClass +0x14, a pointer, PMasterData +0x18). Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb ?<Name>@CJamesCommentMarker@CQ_HobbeCaveScript@NScript@@ and
// ?<Name>@CJamesCommentMarkerAdv@..., Main / Init EAE, GetParentScript UBE, Alloc SI; the constructors only in FableWin.pdb and Ego_d.pdb (Fable.exe has them in line in Alloc).
// The three PDBs have the same record: ParentClass and PMasterData protected, Init and Main private. They also have GetMasterData, which has no copy in Fable.exe.
// Declarations only; FableWin.pdb has the bodies in the class (q_hobbecave.hpp 1693-1740 and 1744-1792), so a row that defines one of them writes it inline.
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_HobbeCaveScript::CJamesCommentMarker : public CEntityScriptBase {   // vtable 0x012D5A5C
public:
    CJamesCommentMarker(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D906D0
    virtual CScriptBase* GetParentScript() const;                        // slot 3  0x00D90770
private:
    virtual void Init();                                                 // slot 2  0x00D90780
    virtual void Main();                                                 // slot 1  0x00D907B0
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
class CQ_HobbeCaveScript::CJamesCommentMarkerAdv : public CEntityScriptBase {   // vtable 0x012D5A78
public:
    CJamesCommentMarkerAdv(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HobbeCaveScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D90A50
    virtual CScriptBase* GetParentScript() const;                        // slot 3  0x00D90AF0
private:
    virtual void Init();                                                 // slot 2  0x00D90B00
    virtual void Main();                                                 // slot 1  0x00D90B30
protected:
    CQ_HobbeCaveScript* ParentClass;                                     // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HobbeCaveScript::CJamesCommentMarker) == 0x1c);
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HobbeCaveScript::CJamesCommentMarkerAdv) == 0x1c);
#endif // FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CJAMESCOMMENTMARKERS
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_HOBBECAVESCRIPT_H
