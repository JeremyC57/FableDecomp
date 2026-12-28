#ifndef FABLE_ENGINE_CQ_NEWOAKVALEINTROSCRIPT_H
#define FABLE_ENGINE_CQ_NEWOAKVALEINTROSCRIPT_H
// Retail opt-in (chunk 797): NScript::CQ_NewOakValeIntroScript, new header (no includer before chunk 797).
// Layout: Ego_r.pdb CQ_NewOakValeIntroScript (struct_layouts_egor.tsv, 320 bytes) at retail offsets PDB - 0x14 (retail
// CLevelScriptBase is 0x48), a further - 4 after each of the eight STLport vectors (12 bytes; Ego_r's are 16): GoodDeedsPerformed
// +0x54, BadDeedsPerformed +0x58, lastVillagerSpeechIdx +0x98, VillagerSpeech* +0x9c..+0xfb, WhichBadDeedsPerformed +0xfc,
// TalkIntermittentTimer +0x104, WatchTimer +0x108; 0x10c bytes (the landed ctor 0x00DAAC00, AddBadDeed 0x00DAEA70,
// GetVillagerSpeechIndex 0x00DAEBF0 and CNOVI_Villager::Main 0x00DADF80 use these offsets; the factory 0x00DBEF70 allocates 0x10C).
// The PDB places the two C3DVectors at the unaligned offsets 138 / 153 (retail +0x76 / +0x85) while the longs stay 4-aligned:
// the class is modelled byte-packed with the PDB's alignment gaps written out (_pad49, _pad97, _pad101).
// Methods: Ego_r.pdb ?<Name>@CQ_NewOakValeIntroScript@NScript@@; AddBadDeed takes the nested enum EBadDeeds (its enumerator names
// are not in the PDB set: callers cast the value). Nested entity scripts forward-declared, CNOVI_Villager modelled.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_NewOakValeIntroScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
#pragma pack(push, 1)
class CQ_NewOakValeIntroScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
    enum EBadDeeds { BD_BARREL_BREAKING=0, BD_DERELICTION_OF_DUTY=1, BD_VIOLENCE=2, BD_TEDDY_TO_BULLY=3, BD_CONCEALED_AFFAIR=4, BD_NUMBER_OF_BAD_DEEDS_POSSIBLE=5 };
#else
    enum EBadDeeds { };
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE
    // Retail opt-in (B12A run 18 trial, row 0x00DAADD0; EXTRA_RULES 2026-11-27 R1/R2): FableWin.pdb register_scripts.obj marks the ctor
    // 0x00DAAC00 and Init `has eh | marked inline`: both bodies in the class; with the ctor here the script vtable 0x012D7A28 is emitted
    // and with it Init. Ctor = the landed 0x00DAAC00 shape (base init only, members default-constructed).
    CQ_NewOakValeIntroScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#else
    CQ_NewOakValeIntroScript(CScriptDataBase*, CGameScriptInterfaceBase&);  // 0x00DAAC00
#endif
    virtual void RegisterMain();                                         // 0x00DAACE0
    virtual void Main();                                                 // 0x00DABAC0
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_INIT_INLINE
    // Inferred: in class (FableWin.pdb register_scripts.obj `marked inline`, R1). 0x00DAADD0.
// Included in the original CQ_NewOakValeIntroScript class declaration.
// One speech series per deed category, gender and numbered line.
#define OAKVALE_SPEECH_LINE(vector, prefix, number) \
    do { vector.push_back(prefix "_" #number); } while (0)

#define OAKVALE_SPEECH_FOUR(vector, prefix) \
    OAKVALE_SPEECH_LINE(vector, prefix, 10); \
    OAKVALE_SPEECH_LINE(vector, prefix, 20); \
    OAKVALE_SPEECH_LINE(vector, prefix, 30); \
    OAKVALE_SPEECH_LINE(vector, prefix, 40)
#define OAKVALE_SPEECH_FIVE(vector, prefix) \
    OAKVALE_SPEECH_FOUR(vector, prefix); \
    OAKVALE_SPEECH_LINE(vector, prefix, 50)
#define OAKVALE_SPEECH_SIX(vector, prefix) \
    OAKVALE_SPEECH_FIVE(vector, prefix); \
    OAKVALE_SPEECH_LINE(vector, prefix, 60)

#define OAKVALE_DEED_SPEECH(group, stem, lines) \
    do { \
        { lines(VillagerSpeechFemale##group, "TEXT_QST_048_VILLAGER_DONE_" stem "_DEEDS_FEMALE"); } \
        { lines(VillagerSpeechMale##group, "TEXT_QST_048_VILLAGER_DONE_" stem "_DEEDS_MALE"); } \
    } while (0)

virtual void Init()
{
    VictimShake = false;
    DadFound = false;
    AttackOver = false;
    DadFinishedIntro = false;
    BullySubdued = false;
    BullyRanOff = false;
    GivenHeroTeddy = false;
    HeroAttackedVictim = false;
    GoodDeedsPerformed = 0;
    BadDeedsPerformed = 0;
    GuardsDealtWithBadDeeds = 0;
    HeroDiscoveredInfidelity = false;
    BarrelManLeftHeroInCharge = false;
    BarrelManSpokenToHeroOnReturn = false;
    InstructionGiven_Barrels = false;
    ReceiveKiss = false;
    ReceiveHug = false;
    BarrelBrokenPersistent = false;
    TalkIntermittentTimer = 0;
    GUIBullyHealthCounter = -999;
    TeddyRuined = false;
    GuardsSpokenOnce = false;
    TalkingToWoman = false;
    GivenSweets = false;
    GivenTheresaChocs = false;
    VictimComplainsAboutLosingTeddy = false;
    if (false) {} else {
        for (int i = 0; i < 5; ++i) {
            WhichBadDeedsPerformed[i] = false;
        }
    }

    OAKVALE_DEED_SPEECH(Bad, "BAD", OAKVALE_SPEECH_SIX);
    OAKVALE_DEED_SPEECH(Both, "BOTH", OAKVALE_SPEECH_FOUR);
    OAKVALE_DEED_SPEECH(Good, "GOOD", OAKVALE_SPEECH_SIX);
    OAKVALE_DEED_SPEECH(Neither, "NO", OAKVALE_SPEECH_FIVE);
}

#undef OAKVALE_DEED_SPEECH
#undef OAKVALE_SPEECH_SIX
#undef OAKVALE_SPEECH_FIVE
#undef OAKVALE_SPEECH_FOUR
#undef OAKVALE_SPEECH_LINE
#else
    virtual void Init();
#endif
    virtual void OnPersist(CPersistContext&);
    void AddBadDeed(EBadDeeds);                                          // 0x00DAEA70
    void AddGoodDeed();
    void AttackStuff();
    void DoMission();
    void ManageQuestCoreMarkers();
    void PostAttackStuff();
    void StartBarrelTimer();
    void WatchBarrels();
    void WatchForGotGold();
    bool VictimShake;                                                    // +0x48
    unsigned char _pad49[3];
    long StopTimeIndex;                                                  // +0x4c
    bool AttackOver;                                                     // +0x50
    bool DadFound;                                                       // +0x51
    bool DadFinishedIntro;                                               // +0x52
    bool DadOfferedRewards;                                              // +0x53
    long GoodDeedsPerformed;                                             // +0x54
    long BadDeedsPerformed;                                              // +0x58
    long GUIGoodDeedCounter;                                             // +0x5c
    long GUIBarrelCounter;                                               // +0x60
    long GUIBullyHealthCounter;                                          // +0x64
    long GuardsDealtWithBadDeeds;                                        // +0x68
    bool BullySubdued;                                                   // +0x6c
    bool BullyRanOff;                                                    // +0x6d
    bool GivenHeroTeddy;                                                 // +0x6e
    bool HeroAttackedVictim;                                             // +0x6f
    bool SpokeAboutFindingTeddy;                                         // +0x70
    bool HeroDiscoveredInfidelity;                                       // +0x71
    bool BarrelManLeftHeroInCharge;                                      // +0x72
    bool BarrelManSpokenToHeroOnReturn;                                  // +0x73
    bool BarrelBrokenInstantaneous;                                      // +0x74
    bool BarrelBrokenPersistent;                                         // +0x75
    C3DVector BarrelBrokenPos;                                           // +0x76
    bool InstructionGiven_Barrels;                                       // +0x82
    bool ReceiveKiss;                                                    // +0x83
    bool ReceiveHug;                                                     // +0x84
    C3DVector WarehouseMeetPoint;                                        // +0x85
    bool TeddyRuined;                                                    // +0x91
    bool GuardsSpokenOnce;                                               // +0x92
    bool TalkingToWoman;                                                 // +0x93
    bool GivenSweets;                                                    // +0x94
    bool GivenTheresaChocs;                                              // +0x95
    bool VictimComplainsAboutLosingTeddy;                                // +0x96
    unsigned char _pad97[1];
    long lastVillagerSpeechIdx;                                          // +0x98
    std::vector<CCharString> VillagerSpeechMaleGood;                     // +0x9c
    std::vector<CCharString> VillagerSpeechMaleBad;                      // +0xa8
    std::vector<CCharString> VillagerSpeechMaleBoth;                     // +0xb4
    std::vector<CCharString> VillagerSpeechMaleNeither;                  // +0xc0
    std::vector<CCharString> VillagerSpeechFemaleGood;                   // +0xcc
    std::vector<CCharString> VillagerSpeechFemaleBad;                    // +0xd8
    std::vector<CCharString> VillagerSpeechFemaleBoth;                   // +0xe4
    std::vector<CCharString> VillagerSpeechFemaleNeither;                // +0xf0
    bool WhichBadDeedsPerformed[5];                                      // +0xfc
    unsigned char _pad101[3];
    CTimer TalkIntermittentTimer;                                        // +0x104
    CTimer WatchTimer;                                                   // +0x108
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
    class CNOVI_BarrelMan;
#endif
    class CNOVI_LiveFather;                                              // Alloc 0x00DAC2C0
    class CNOVI_Theresa;                                                 // Alloc 0x00DAC420
    class CNOVI_Guard;                                                   // Alloc 0x00DAC580
    class CNOVI_Villager;                                                // Alloc 0x00DADE50
    class CNOVI_Bully;                                                   // Alloc 0x00DAEC60
    class CNOVI_Victim;                                                  // Alloc 0x00DAEDE0
    class CNOVI_TeddyGirl;                                               // Alloc 0x00DAEF50
    class COVI_DeadFather;
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES
    class CNOVI_AffairMan;                                               // Alloc 0x00DB0880
    class CNOVI_BarrelThug;                                              // Alloc 0x00DB6B40
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES2
    class CNOVI_AffairWife;                                              // Alloc 0x00DB29A0
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
    class CNOVI_AffairWoman;                                             // Alloc 0x00DB1DB0
    class CNOVI_BookTrader;                                              // Alloc 0x00DB3E30
    class CNOVI_Barrel;                                                  // Alloc 0x00DB7D00
    class CNOVI_CreatedBeetle;                                           // Alloc 0x00DB7FF0
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00DBEF70 NScript::CQ_NewOakValeIntroScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // script factory ?Alloc@CQ_NewOakValeIntroScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    // (Ego_r.pdb + FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Its
    // constructor 0x00DAAC00 ??0CQ_NewOakValeIntroScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb) is
    // declared above. In-class Alloc body only, no layout change.
public:
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_NewOakValeIntroScript(data, game); }
#endif
};
#pragma pack(pop)
// The villager entity script (Ego_r.pdb CNOVI_Villager, 32 bytes: ParentClass +0x14, PMasterData +0x18, HeroDidHitMe +0x1c; the
// landed Init 0x00DADF00 clears +0x1c). Entity vtable 0x012D8678 (landed Alloc 0x00DADE50): slot 1 Main 0x00DADF80, slot 2 Init.
class CQ_NewOakValeIntroScript::CNOVI_Villager : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DADE50
    virtual CScriptBase* GetParentScript() const;                        // 0x00DADEF0
private:
    virtual void Main();                                                 // 0x00DADF80
    virtual void Init();                                                 // 0x00DADF00
    long GetVillagerSpeechIndex(long);                                   // 0x00DAEBF0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool HeroDidHitMe;                                                   // +0x1c
};
}
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES
// Retail opt-in (chunk 803): two more entity scripts. Ego_r.pdb layouts (struct_layouts_egor.tsv, entity offsets equal retail's:
// CEntityScriptBase is 0x14 in both): CNOVI_AffairMan 36 bytes (EncounterOver +0x1c, SaidFirstRangedComment +0x1d,
// HeroAgreedToKeepQuiet +0x1e, HeroSaidHeWouldReportMan +0x1f, BadgerIndex +0x20), CNOVI_BarrelThug 36 bytes (DoneIntro +0x1c,
// LastTimeSpoken +0x20); the landed Allocs 0x00DB0880 / 0x00DB6B40 allocate 0x24. Entity vtables 0x012D89EC (AffairMan: 0 scalar
// deleting dtor 0x00DB0930, 1 Main 0x00DB09E0, 2 Init 0x00DB0950, 3 GetParentScript 0x00DB0920) and 0x012D9234 (BarrelThug: 0
// 0x00DB6C40, 1 Main 0x00DB6C60, 2 Init 0x00DB6BF0, 3 GetParentScript 0x00DB6BE0); Main / Init are private (PDB EAEXXZ).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_AffairMan : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB0880
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB0920
private:
    virtual void Main();                                                 // 0x00DB09E0
    virtual void Init();                                                 // 0x00DB0950
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool EncounterOver;                                                  // +0x1c
    bool SaidFirstRangedComment;                                         // +0x1d
    bool HeroAgreedToKeepQuiet;                                          // +0x1e
    bool HeroSaidHeWouldReportMan;                                       // +0x1f
    long BadgerIndex;                                                    // +0x20
};
class CQ_NewOakValeIntroScript::CNOVI_BarrelThug : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB6B40
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB6BE0
private:
    virtual void Main();                                                 // 0x00DB6C60
    virtual void Init();                                                 // 0x00DB6BF0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool DoneIntro;                                                      // +0x1c
    long LastTimeSpoken;                                                 // +0x20
};
}
FABLE_STATIC_ASSERT_AT(174, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_AffairMan) == 0x24);
FABLE_STATIC_ASSERT_AT(175, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_BarrelThug) == 0x24);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES2
// Retail opt-in (chunk 806): two more entity scripts. Ego_r.pdb layouts (struct_layouts_egor.tsv, entity offsets equal retail's:
// CEntityScriptBase is 0x14 in both): CNOVI_AffairWife 32 bytes (GoingForHusband +0x1c, ForceFirstTimeSpeak +0x1d,
// SaidRunningLine +0x1e), CNOVI_TeddyGirl 32 bytes (DoneIntro +0x1c, FoundTeddy +0x1d, SpokeAboutFindingTeddy +0x1e, HeroHitMe
// +0x1f); retail Main 0x00DB2B10 / 0x00DAF080 read these offsets, the Allocs 0x00DB29A0 / 0x00DAEF50 allocate 0x20. Entity vtables
// 0x012D8C98 (AffairWife: 0 scalar deleting dtor 0x00DB2A50, 1 Main 0x00DB2B10, 2 Init 0x00DB2A70, 3 GetParentScript 0x00DB2A40)
// and 0x012D87D4 (TeddyGirl: 0 0x00DAF060, 1 Main 0x00DAF080, 2 Init 0x00DAF000, 3 GetParentScript 0x00DAEFF0); Main / Init are
// private (PDB EAEXXZ), GivenTeddy private (PDB ?GivenTeddy@CNOVI_TeddyGirl@CQ_NewOakValeIntroScript@NScript@@AAEXXZ, 0x00DB0600).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_AffairWife : public CEntityScriptBase {
public:
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_CNOVI_AFFAIRWIFE_CTOR   // Opt-in: Alloc 0x00DB29A0 expands this constructor
    CNOVI_AffairWife(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&);
#endif
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB29A0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB2A40
private:
    virtual void Main();                                                 // 0x00DB2B10
    virtual void Init();                                                 // 0x00DB2A70
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool GoingForHusband;                                                // +0x1c
    bool ForceFirstTimeSpeak;                                            // +0x1d
    bool SaidRunningLine;                                                // +0x1e
};
class CQ_NewOakValeIntroScript::CNOVI_TeddyGirl : public CEntityScriptBase {
public:
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_CNOVI_TEDDYGIRL_CTOR   // Opt-in: Alloc 0x00DAEF50 expands this constructor
    CNOVI_TeddyGirl(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&);
#endif
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAEF50
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAEFF0
private:
    virtual void Main();                                                 // 0x00DAF080
    virtual void Init();                                                 // 0x00DAF000
    void GivenTeddy();                                                   // 0x00DB0600
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool DoneIntro;                                                      // +0x1c
    bool FoundTeddy;                                                     // +0x1d
    bool SpokeAboutFindingTeddy;                                         // +0x1e
    bool HeroHitMe;                                                      // +0x1f
};
}
FABLE_STATIC_ASSERT_AT(217, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWife) == 0x20);
FABLE_STATIC_ASSERT_AT(218, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_TeddyGirl) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_VICTIM_LIVEFATHER
// Retail opt-in (chunk 807): the two entity scripts the default body forward-declares. Ego_r.pdb layouts (struct_layouts_egor.tsv,
// entity offsets equal retail's: CEntityScriptBase is 0x14 in both): CNOVI_Victim 32 bytes (DisplayedGameInfo +0x1c, DoneThanks
// +0x1d), CNOVI_LiveFather 32 bytes (PenniesGiven +0x1c); retail Main 0x00DBCD60 / 0x00DB86B0 read these offsets. Entity vtables
// 0x012D87B8 (Victim: 0 scalar deleting dtor 0x00DAEE90, 1 Main 0x00DBCD60, 2 Init 0x00DAEEB0, 3 GetParentScript 0x00DAEE80) and
// 0x012D8388 (LiveFather: 0 0x00DAC370, 1 Main 0x00DB86B0, 2 Init 0x00DAC390, 3 GetParentScript 0x00DAC360); Main / Init are
// private (Ego_r.pdb ?Main@CNOVI_Victim@CQ_NewOakValeIntroScript@NScript@@EAEXXZ and the LiveFather / Init spellings).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_Victim : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAEDE0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAEE80
private:
    virtual void Main();                                                 // 0x00DBCD60
    virtual void Init();                                                 // 0x00DAEEB0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool DisplayedGameInfo;                                              // +0x1c
    bool DoneThanks;                                                     // +0x1d
};
class CQ_NewOakValeIntroScript::CNOVI_LiveFather : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAC2C0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAC360
private:
    virtual void Main();                                                 // 0x00DB86B0
    virtual void Init();                                                 // 0x00DAC390
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long PenniesGiven;                                                   // +0x1c
};
}
FABLE_STATIC_ASSERT_AT(254, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Victim) == 0x20);
FABLE_STATIC_ASSERT_AT(255, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_LiveFather) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_GUARD
// Retail opt-in (chunk 809): the NOVI_Guard entity script. Ego_r.pdb layout (struct_layouts_egor.tsv, entity offsets equal
// retail's: CEntityScriptBase is 0x14 in both): CNOVI_Guard 28 bytes (ParentClass +0x14, PMasterData +0x18); the landed Alloc
// 0x00DAC580 allocates 0x1c. Entity vtable 0x012D83C0 (0 scalar deleting dtor 0x00DAC630, 1 Main 0x00DAC760, 2 Init 0x00DAC650,
// 3 GetParentScript 0x00DAC620, all landed as CNOVI_Guard); Main / Init are private (Ego_r.pdb and FableWin.pdb
// ?Main@CNOVI_Guard@CQ_NewOakValeIntroScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_Guard : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAC580
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAC620
private:
    virtual void Main();                                                 // 0x00DAC760
    virtual void Init();                                                 // 0x00DAC650
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(276, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Guard) == 0x1c);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BARRELMAN_THERESA
// Retail opt-in (chunk 813): the BarrelMan and Theresa entity scripts. Ego_r.pdb layouts (struct_layouts_egor.tsv, entity offsets
// equal retail's: CEntityScriptBase is 0x14 in both): CNOVI_BarrelMan 36 bytes (ComplainedAboutStock +0x1c, HeroLetMeDown +0x1d,
// OverheardYet +0x1e, MyPhase +0x20, original EMyPhase names and private field access proved by both original PDB records), CNOVI_Theresa 32 bytes (spoken_already +0x1c, DoneIntro +0x1d); retail Main 0x00DB5330 / 0x00DB97A0 read these offsets.
// Entity vtables 0x012D9014 (BarrelMan: 0 scalar deleting dtor 0x00DB5310, 1 Main 0x00DB5330, 2 Init 0x00DB5260, 3 GetParentScript
// 0x00DB5250; Alloc 0x00DB51B0 stores it) and 0x012D83A4 (Theresa: 0 0x00DAC4D0, 1 Main 0x00DB97A0, 2 Init 0x00DAC4F0, 3
// GetParentScript 0x00DAC4C0; Alloc 0x00DAC420); Main / Init are private (Ego_r.pdb / FableWin.pdb
// ?Main@CNOVI_BarrelMan@CQ_NewOakValeIntroScript@NScript@@EAEXXZ, ?Main@CNOVI_Theresa@CQ_NewOakValeIntroScript@NScript@@EAEXXZ).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_BarrelMan : public CEntityScriptBase {
public:
    typedef CQ_NewOakValeIntroScript TParentClass;
    CNOVI_BarrelMan(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB51B0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB5250
    CQ_SunnyvaleMasterData* GetMasterData();
private:
    virtual void Main();                                                 // 0x00DB5330
    virtual void Init();                                                 // 0x00DB5260
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    enum EMyPhase { PHASE_WAITING=0, PHASE_WALKING_AWAY=1, PHASE_AWAY=2, PHASE_RETURNING=3, PHASE_RETURNED=4, PHASE_OVER=5 };
    bool ComplainedAboutStock;                                           // +0x1c
    bool HeroLetMeDown;                                                  // +0x1d
    bool OverheardYet;                                                   // +0x1e
    EMyPhase MyPhase;                                                    // +0x20
};
class CQ_NewOakValeIntroScript::CNOVI_Theresa : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAC420
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAC4C0
private:
    virtual void Main();                                                 // 0x00DB97A0
    virtual void Init();                                                 // 0x00DAC4F0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool spoken_already;                                                 // +0x1c
    bool DoneIntro;                                                      // +0x1d
};
}
FABLE_STATIC_ASSERT_AT(321, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_BarrelMan) == 0x24);
FABLE_STATIC_ASSERT_AT(322, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Theresa) == 0x20);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BULLY // Retail opt-in (Codex pass 21): original PDB nested owner and native Alloc/vtable; rebased hand811 model.
// Retail opt-in (chunk 811): the NOVI_Bully entity script. Ego_r.pdb layout (struct_layouts_egor.tsv, entity offsets equal
// retail's: CEntityScriptBase is 0x14 in both): CNOVI_Bully 44 bytes (ParentClass +0x14, PMasterData +0x18, InitialHealth +0x1c,
// HitsTaken +0x20, DoneIntro +0x24, SaidPieceAboutAttackingVictim +0x25, SpokenOnFirstProximity +0x26, IntimidateSpeechLoop
// +0x28); retail Main 0x00DBB310 reads these offsets. Entity vtable 0x012D879C (0 scalar deleting dtor 0x00DAED10, 1 Main
// 0x00DBB310, 2 Init 0x00DAED30, 3 GetParentScript 0x00DAED00) that Alloc 0x00DAEC60 stores; Main / Init are private virtual and
// GivenTeddy 0x00DBCD00 private (Ego_r.pdb ?Main@CNOVI_Bully@CQ_NewOakValeIntroScript@NScript@@EAEXXZ,
// ?GivenTeddy@CNOVI_Bully@CQ_NewOakValeIntroScript@NScript@@AAEXXZ).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_Bully : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DAEC60
    virtual CScriptBase* GetParentScript() const;                        // 0x00DAED00
private:
    virtual void Main();                                                 // 0x00DBB310
    virtual void Init();                                                 // 0x00DAED30
    void GivenTeddy();                                                   // 0x00DBCD00
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    long InitialHealth;                                                  // +0x1c
    long HitsTaken;                                                      // +0x20
    bool DoneIntro;                                                      // +0x24
    bool SaidPieceAboutAttackingVictim;                                  // +0x25
    bool SpokenOnFirstProximity;                                         // +0x26
    long IntimidateSpeechLoop;                                           // +0x28
};
}
FABLE_STATIC_ASSERT_AT(352, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Bully) == 0x2c);
#endif
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3
// Retail opt-in (agentNF163, 2026-11-20): the last five entity scripts, so Main 0x00DABAC0 can bind all sixteen PDB Alloc spellings.
// Ego_r.pdb layouts (struct_layouts_egor.tsv, entity offsets equal retail's: CEntityScriptBase is 0x14 in both): CNOVI_AffairWoman
// 28 bytes, CNOVI_BookTrader 32 bytes (DoneIntro +0x1c), CNOVI_Barrel / CNOVI_CreatedBeetle / COVI_DeadFather 28 bytes (ParentClass
// +0x14, PMasterData +0x18); the landed Allocs 0x00DB1DB0 / 0x00DB3E30 / 0x00DB7D00 / 0x00DB7FF0 / 0x00DB81B0 allocate 0x1c / 0x20 /
// 0x1c / 0x1c / 0x1c. Virtuals: exactly the members both Ego_r.pdb and FableWin.pdb name for each class (Main / Init / OnPredicateFail
// private EAEXXZ, GetParentScript public UBEPAVCScriptBase@@XZ); entity vtables 0x012D8C08 (AffairWoman), 0x012D8E80 (BookTrader),
// 0x012D94F0 (Barrel), 0x012D9560 (CreatedBeetle), 0x012D957C (DeadFather).
namespace NScript {
class CQ_NewOakValeIntroScript::CNOVI_AffairWoman : public CEntityScriptBase {
public:
#if defined(FABLE_RETAIL_NOVI_AFFAIR_WOMAN_MAIN_PASS33) || defined(FABLE_RETAIL_NOVI_AFFAIR_WOMAN_ALLOC_PASS33) || defined(FABLE_TEST_AFFAIR_WOMAN_CTOR)
    // Inferred: register_scripts.obj flags the constructor, Alloc and Main inline.
    // FableWin module 23 at 02096450, 02096390 and 020965b0, respectively.
    CNOVI_AffairWoman(CQ_NewOakValeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
    {
        PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
    }
#endif
#if defined(FABLE_RETAIL_NOVI_AFFAIR_WOMAN_MAIN_PASS33) || defined(FABLE_RETAIL_NOVI_AFFAIR_WOMAN_ALLOC_PASS33)
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CNOVI_AffairWoman(parent, data, me));
    }
#else
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB1DB0
#endif
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB1E50
private:
#ifdef FABLE_RETAIL_NOVI_AFFAIR_WOMAN_MAIN_PASS33
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        SetPredicate(CIsThingConscious(Me));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptGameResourceObjectScriptedThingBase seh_me;
        if (seh_me.IsValid()) seh_me.Release();
        while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        CScriptThing AffairWife = Game.GetThingWithScriptName("NOVI_AffairWife");
        CScriptThing AffairMan = Game.GetThingWithScriptName("NOVI_AffairMan");
        if (false) {} else for (;; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (IsDistanceFromThingToPositionOver(Me, Me.GetHomePos(), 0.1f)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                float local_range = 0.0f;
                C3DVector local_position = Me.GetHomePos();
                EScriptEntityMoveType local_movetype = ENTITY_MOVE_WALK;
                while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                ParentClass.TalkingToWoman = true;
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                if (seh_me.IsValid()) seh_me.Release();
                while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_ON_HIT", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                ParentClass.AddBadDeed(CQ_NewOakValeIntroScript::BD_VIOLENCE);
                ParentClass.TalkingToWoman = false;
            }
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                ParentClass.TalkingToWoman = true;
                seh_me.ClearAllActions();
                seh_me.ClearCommands();
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                Game.EntitySetFacingAngleTowardsThing(AffairMan, Game.GetHero(), false);
                if (seh_me.IsValid()) seh_me.Release();
                while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_BUSY", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                Game.EntitySetFacingAngleTowardsThing(AffairMan, Me, false);
                ParentClass.TalkingToWoman = false;
            }
            if (ParentClass.ReceiveKiss && !seh_me.IsPerformingScriptTask()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                seh_me.PlayAnimation("RECEIVE_KISS", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                ParentClass.ReceiveKiss = false;
            }
            if (ParentClass.ReceiveHug && !seh_me.IsPerformingScriptTask()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                seh_me.PlayAnimation("RECEIVE_HUG", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
                ParentClass.ReceiveHug = false;
            }
            if (IsDistanceBetweenThingsUnder(Me, AffairWife, 5.0f)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptThing RunOffPos = Game.GetThingWithScriptName("AffairWomanRunOffPoint");
                Game.EntitySetAsUseMovementInActions(Me, true);
                Game.SetIsPushableByHero(Me, true);
                {
                    float local_range = 0.0f;
                    C3DVector local_position = RunOffPos.GetPos();
                    EScriptEntityMoveType local_movetype = ENTITY_MOVE_RUN;
                    while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (seh_me.IsValid()) seh_me.Release();
                while (Game.IsCameraPosOnScreen(Me.GetPos())) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                Game.RemoveThing(Me, false, true);
                return;
            }
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
#else
    virtual void Main();                                                 // 0x00DB1F00
#endif
    virtual void Init();                                                 // 0x00DB1E80
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
class CQ_NewOakValeIntroScript::CNOVI_BookTrader : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB3E30
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BOOKTRADER_TEST_DECLS
    // Test only: the entity constructor the landed Alloc 0x00DB3E30 expands (base and ParentClass in the init list, PMasterData
    // assigned in the body, DoneIntro left as allocated), and the implicit virtual destructor (scalar deleting 0x00DB3EE0).
    CNOVI_BookTrader(CQ_NewOakValeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
    virtual ~CNOVI_BookTrader();
#endif
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB3ED0
private:
    virtual void Main();                                                 // 0x00DB3FA0
    virtual void Init();                                                 // 0x00DB3F00
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool DoneIntro;                                                      // +0x1c
};
class CQ_NewOakValeIntroScript::CNOVI_Barrel : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3_CTOR
    // Opt-in (row 0x00DB7D00): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CNOVI_Barrel@CQ_NewOakValeIntroScript@NScript@@.
public:
    CNOVI_Barrel(CQ_NewOakValeIntroScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB7D00
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB7DA0
private:
    virtual void Main();                                                 // 0x00DB7E10
    virtual void OnPredicateFail();                                      // 0x00DB7DB0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
class CQ_NewOakValeIntroScript::CNOVI_CreatedBeetle : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB7FF0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB8090
private:
    virtual void Main();                                                 // 0x00DB80C0
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
class CQ_NewOakValeIntroScript::COVI_DeadFather : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_NewOakValeIntroScript&, CScriptDataBase*, const CScriptThing&); // 0x00DB81B0
    virtual CScriptBase* GetParentScript() const;                        // 0x00DB8250
private:
    virtual void Main();                                                 // 0x00DB8300
    virtual void Init();                                                 // 0x00DB8290
    virtual void OnPredicateFail();                                      // 0x00DB8260
protected:
    CQ_NewOakValeIntroScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(426, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman) == 0x1c);
FABLE_STATIC_ASSERT_AT(427, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_BookTrader) == 0x20);
FABLE_STATIC_ASSERT_AT(428, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Barrel) == 0x1c);
FABLE_STATIC_ASSERT_AT(429, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_CreatedBeetle) == 0x1c);
FABLE_STATIC_ASSERT_AT(430, sizeof(NScript::CQ_NewOakValeIntroScript::COVI_DeadFather) == 0x1c);
#endif
FABLE_STATIC_ASSERT_AT(354, sizeof(NScript::CQ_NewOakValeIntroScript) == 0x10c);
FABLE_STATIC_ASSERT_AT(355, sizeof(NScript::CQ_NewOakValeIntroScript::CNOVI_Villager) == 0x20);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_NEWOAKVALEINTROSCRIPT_H
