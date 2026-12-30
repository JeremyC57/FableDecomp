#if defined(FABLE_RETAIL_SEXPSPENDUNDO_ONLY) && !defined(FABLE_RETAIL_CTCINVENTORYEXPERIENCE)
// NF58 opt-in (round 7, rows 0x00579FD8 / 0x0057A060 and their insert_unique 0x0057A124 / 0x0057A1AA): only the global
// SExpSpendUndo record (Ego_r.pdb, the value type of CTCInventoryExperience::UndoableStatBuys / UndoableAbilityBuys), for
// the out-of-line STLport tree members of those two maps; the same text as the full model below, without the class chain.
#ifndef FABLE_ENGINE_SEXPSPENDUNDO_ONLY_H
#define FABLE_ENGINE_SEXPSPENDUNDO_ONLY_H
#include "stlport/fable_containers.h"
class CTCHeroExperience;
struct SExpSpendUndo {
#ifdef FABLE_RETAIL_SEXPSPENDUNDO_CTOR_DECL
    // Opt-in (cp M08, rows 0x005785B3 / 0x005786B5): Ego_r.pdb ??0SExpSpendUndo@@QAE@XZ, out of line in retail (0x005797A4: the four lists, then
    // Levels and the eight values zeroed). Without it the implicit constructor leaves the longs unset and its copy differs. Declaration only.
    SExpSpendUndo();                                         // 0x005797A4
#endif
    void SaveBefore(CTCHeroExperience*);
    void SaveAfter(CTCHeroExperience*);
    void RevertExperiencePoints(CTCHeroExperience*);
    std::list<long> Generals;
    std::list<long> Strengths;
    std::list<long> Skills;
    std::list<long> Wills;
    long Levels;
    long General;
    long Strength;
    long Skill;
    long Will;
    long aGeneral;
    long aStrength;
    long aSkill;
    long aWill;
};
#endif
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#ifndef FABLE_ENGINE_CTCINVENTORYEXPERIENCE_H
#define FABLE_ENGINE_CTCINVENTORYEXPERIENCE_H
// Retail opt-in (chunk 735, rows 0x005729D8 AddStatToList / 0x00573792 AddStatToListPC / 0x00570332 AddAbilityToList /
// 0x00571280 AddAbilityToListPC / 0x00577AC0 OpenInventoryInternalPC): the thing component on its two RTTI bases
// (.?AVCTCInventoryExperience@@: NInventory::CTCInventoryBase at +0, sizeof 0x130, and NHeroInformationScreens::CBase at
// +0x130 = 304, rtti_bases.tsv), the members at the generated retail offsets below with their Ego_r.pdb names and types
// (STLport 4.6 sizes: map / vector 12 bytes, list 4). Members the rows touch are typed; the rest keep the generated opaque
// storage. Methods: Ego_r.pdb spellings and access (the A-prefixed private ones are private, Q public). Define
// FABLE_RETAIL_CTCBASE (polymorphic CTCBase) with it.
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/NHeroInformationScreens_CBase.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/EHeroAbility.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CSliderAnimator.h"
enum EHeroTrainableStatType;                                            // MS forward enum
class CRGBFloatColour;
class CTCHeroExperience;
class CTCHeroStats;
class CTCInventoryAbilities;
namespace NUISystem { class CYesNo; }
namespace NUISystem { class CList; class CViewport; }
// Ego_r.pdb SExpSpendUndo (global struct, 84 bytes there; four STLport lists of 4 bytes in retail): the per-stat / per-ability
// undo record of the experience-spending screen.
struct SExpSpendUndo {
#ifdef FABLE_RETAIL_SEXPSPENDUNDO_CTOR_DECL
    // Opt-in (cp M08, rows 0x005785B3 / 0x005786B5): Ego_r.pdb ??0SExpSpendUndo@@QAE@XZ, out of line in retail (0x005797A4: the four lists, then
    // Levels and the eight values zeroed). Without it the implicit constructor leaves the longs unset and its copy differs. Declaration only.
    SExpSpendUndo();                                         // 0x005797A4
#endif
    void SaveBefore(CTCHeroExperience*);
    void SaveAfter(CTCHeroExperience*);
    void RevertExperiencePoints(CTCHeroExperience*);
    std::list<long> Generals;
    std::list<long> Strengths;
    std::list<long> Skills;
    std::list<long> Wills;
    long Levels;
    long General;
    long Strength;
    long Skill;
    long Will;
    long aGeneral;
    long aStrength;
    long aSkill;
    long aWill;
};
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
// Opt-in (agent DEF35, 2026-12-07, row 0x0056FC5D GlobalUpdate): Ego_r.pdb ExperienceSpendEvent (global struct, 8 bytes: enable +0,
// initiate +1, time +4; struct_layouts_egor.tsv), the type of ExperienceSpendAdd +0x1c8 / ExperienceSpendRemove +0x1d0 below.
struct ExperienceSpendEvent {
    bool enable;
    bool initiate;
    long time;
};
#endif
class CTCInventoryExperience : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
#ifdef FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
    // Opt-in of the row that stores the class table 0x0124F11C: every virtual function as FableWin.pdb lists it for the class, and the constructor.
    // Needs FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO and _SPENDEVENT.
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCInventoryExperience();
    virtual void OnKill();
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnItemSelected(long, bool &);
    virtual void OpenInventoryInternal(bool);
    virtual void OpenInventoryInternalPC(bool);
    virtual void OpenInventory();
    virtual void OpenInventoryOld();
    virtual void CloseInventory();
    virtual void CloseInventoryInternal(bool);
    virtual void CloseInventoryInternalPC(bool);
    virtual void OnChangeCategory();
    virtual void GlobalUpdate(bool);
    virtual void ProcessInventoryInputUp();
    virtual void ProcessInventoryInputDown();
    virtual void ProcessInventoryInputLeft();
    virtual void ProcessInventoryInputRight();
    virtual void ProcessButtonAHeld();
    virtual void ProcessButtonAReleased();
    virtual void ProcessButtonBHeld();
    virtual void ProcessButtonBReleased();
    virtual void ProcessButtonXHeld();
    virtual void ProcessButtonXReleased();
    virtual void ProcessButtonYHeld();
    virtual void ProcessButtonYReleased();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
    virtual void UpdateMenuScrollButtonsItem();
    virtual void SetInventorySelectionState(NInventory::CTCInventoryBase::EInventorySelectionState);
    CTCInventoryExperience(CThing& thing);                   // 0x0057832D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDINFO
    // Opt-in (row 0x00578BDE std::allocator<ExperienceSpendInfo>::allocate): Ego_r.pdb CTCInventoryExperience::ExperienceSpendInfo, 12 bytes, the
    // element of the three ExperienceSpendValues vectors (+0x1E0, +0x1EC, +0x1F8). No layout change.
    struct ExperienceSpendInfo {
        long currentSpend;                                                   // +0x0
        long initialSpend;                                                   // +0x4
        long levelUpSpend;                                                   // +0x8
    };
#endif
#ifdef FABLE_RETAIL_QUICKACCESS_MAGIC_TEST_PASS27
    CTCInventoryExperience(CThing&);
    virtual ~CTCInventoryExperience();
#endif
    CWideString GetExperienceStatName(long);                                        // 0x0056F26F
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_INTERFACETYPE
    // Row 0x005AD571: ?StatGetInterfaceType@CTCInventoryExperience@@SI?AW4ETCInterfaceType@@XZ, inline (the expanded GetTC tests 0x16).
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_INVENTORY_EXPERIENCE; }
#endif
    CCharString GetExperienceStatMovieName(EHeroTrainableStatType);                 // 0x0056E6B6
    CWideString GetExperienceStatDescription(long,long);                            // 0x0056FDC3
    CRGBFloatColour GetExperienceStatColour(EHeroTrainableStatType);                // 0x0056ED74
    CWideString GetExperienceAbilityName(long);                                     // 0x0056F2BD
    CWideString GetExperienceAbilityMovieName(EHeroAbility);                        // 0x0056E75F
    CWideString GetExperienceAbilityDescription(long,long);                         // 0x0056FE7C
    CRGBFloatColour GetExperienceAbilityColour(EHeroAbility);                       // 0x0056EDD2
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_STATPIC
    // Opt-in (row 0x0056F177): Ego_r.pdb, FableWin.pdb and Ego_d.pdb
    // ?GetExperienceStatPic@CTCInventoryExperience@@QAEPAVCComponent@NUISystem@@W4EHeroTrainableStatType@@@Z (public). Declaration only.
    NUISystem::CComponent* GetExperienceStatPic(EHeroTrainableStatType);            // 0x0056F177
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_TRAINABLESTATTYPE
    // NF89 opt-in (row 0x0056E632): Ego_r.pdb + FableWin.pdb ?GetHeroTrainableStatType@CTCInventoryExperience@@QAE?AW4EHeroTrainableStatType@@J@Z
    // (public, out of line at 0x0056E632; the landed caller 0x0057229B binds this spelling). Declaration only.
    EHeroTrainableStatType GetHeroTrainableStatType(long button);                   // 0x0056E632
#endif
#if !defined(FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS) && !defined(FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE)
    virtual void OpenInventoryInternalPC(bool);                                     // 0x00577AC0
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_TRAINABLEABILITYTYPE
    // Opt-in (row 0x0056E674): Ego_r.pdb + FableWin.pdb ?GetHeroTrainableAbilityType@CTCInventoryExperience@@QAE?AW4EHeroAbility@@J@Z. Declaration only.
    EHeroAbility GetHeroTrainableAbilityType(long button);                          // 0x0056E674
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_UPDATESPEND
    // Opt-in (row 0x00572636): Ego_r.pdb + FableWin.pdb ?UpdateExperienceSpendStat@CTCInventoryExperience@@QAEXXZ and
    // ?UpdateExperienceSpendAbility@CTCInventoryExperience@@QAEXXZ. Declarations only.
    void UpdateExperienceSpendStat();                                               // 0x0057229B
    void UpdateExperienceSpendAbility();                                            // 0x0057238F
#endif
    long GetOriginalExperience(long);                                               // 0x0056EA9A
    void SaveExperienceValuesForCountDown();                                        // 0x00570161
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_UNDO
    // Opt-in (chunk 1005): Ego_r.pdb / FableWin.pdb ?UndoBuyAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@_N@Z (0x00576C4F) and
    // ?UndoBuyStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@_N@Z (0x00576ED1), public.
    void UndoBuyAbility(EHeroAbility, bool);
    void UndoBuyStat(EHeroTrainableStatType, bool);
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_BUY
    // NF61 opt-in (round 7, rows 0x005786B5 / 0x005785B3): Ego_r.pdb ?BuyStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@J@Z
    // (0x005786B5) and ?BuyAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@J@Z (0x005785B3), public. Declarations only.
    void BuyStat(EHeroTrainableStatType, long);
    void BuyAbility(EHeroAbility, long);
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDACTIONS
    // Opt-in (HP38, F569-2, row 0x00576C0B ProcessExperienceActionAssign): Ego_r.pdb + FableWin.pdb, public, out of line in retail:
    // ?SpendExperienceOnStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@@Z (0x005746F7),
    // ?SpendExperienceOnAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@@Z (0x005747A3),
    // ?UpdateExperienceSpendLevelUp@CTCInventoryExperience@@QAEXXZ (0x005721FA) and ?ProcessExperienceActionAssign@CTCInventoryExperience@@QAEXXZ
    // (0x00576C0B). Declarations only: no layout change.
    void SpendExperienceOnStat(EHeroTrainableStatType stat);               // 0x005746F7
    void SpendExperienceOnAbility(EHeroAbility ability);                   // 0x005747A3
    void UpdateExperienceSpendLevelUp();                                   // 0x005721FA
    void ProcessExperienceActionAssign();                                  // 0x00576C0B
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSBUTTONBRELEASED
    // DEF39 opt-in (row 0x00576C39, F38-2): Ego_r.pdb + FableWin.pdb ?ProcessButtonBReleased@CTCInventoryExperience@@UAEXXZ (public, the
    // override of NInventory::CTCInventoryBase slot 59, vtable 0x0124F11C slot 59 = 0x00576C39). Declaration only, no layout change.
    // Needs FABLE_RETAIL_CTCINVENTORYBASE_VTABLE.
    virtual void ProcessButtonBReleased();                                 // 59 0x00576C39
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_HELDFORWARDS
    // Opt-in (PLAN6 producer P3, rows 0x0056E60A / 0x0056E62D): Ego_r.pdb + FableWin.pdb ?ProcessButtonBHeld@CTCInventoryExperience@@UAEXXZ
    // and ?ProcessButtonYHeld@CTCInventoryExperience@@UAEXXZ, the overrides of NInventory::CTCInventoryBase slots 55 / 57 (vtable 0x0124F11C
    // slot 55 = 0x0056E60A, slot 57 = 0x0056E62D; each a jmp to the base body). Declaration only, no layout change.
    // Needs FABLE_RETAIL_CTCINVENTORYBASE_VTABLE.
    virtual void ProcessButtonBHeld();                                     // 55 0x0056E60A
    virtual void ProcessButtonYHeld();                                     // 57 0x0056E62D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDVALUES
    // NF79 opt-in (round 7, row 0x00574576 OpenInventoryOld): Ego_r.pdb + FableWin.pdb ?InitialiseExperienceSpendValues@CTCInventoryExperience@@QAEXXZ
    // (0x005724CD) and ?ResetExperienceSpendValues@CTCInventoryExperience@@QAEXXZ (0x0056F03D), public, out of line. Declarations only.
    void InitialiseExperienceSpendValues();                                         // 0x005724CD
    void ResetExperienceSpendValues();                                              // 0x0056F03D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_GLOBALUPDATE
    // Opt-in (agent DEF35, 2026-12-07, row 0x0056FC5D): Ego_r.pdb / FableWin.pdb ?GlobalUpdate@CTCInventoryExperience@@UAEX_N@Z, the
    // CTCBase slot-26 override (public virtual, out of line at 0x0056FC5D). Declaration only.
    virtual void GlobalUpdate(bool paused);                                         // 26 0x0056FC5D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS
    // Opt-in (chunk 1005): the Ego_r.pdb virtual overrides of the rows of that chunk (vtable 0x0124F11C; slot 29 = 0x0056EF2D,
    // 31 = 0x0056F30B, 86 = 0x00577216 OpenInventoryInternal, 87 = 0x00577AC0 OpenInventoryInternalPC above, 89 / 90 the
    // CloseInventoryInternal(PC) pair 0x0057770A / 0x005778CA). The class's five new virtuals are declared here in retail slot
    // order 86..90 (OpenInventoryInternal, OpenInventoryInternalPC, Ego_r / FableWin ?OpenInventoryOld@CTCInventoryExperience@@UAEXXZ
    // 0x00574576, CloseInventoryInternal, CloseInventoryInternalPC; CloseInventory 0x0056F30B calls slot 89), so the default
    // path's OpenInventoryInternalPC declaration above is skipped under this opt-in.
    virtual void UpdateMenuScrollButtonsItem();                                     // 0x0056EF2D slot 29
#ifdef FABLE_RETAIL_EXPERIENCE_OPEN_PASS33
    virtual void OpenInventory();
#endif
    virtual void CloseInventory();                                                  // 0x0056F30B slot 31
    virtual void OpenInventoryInternal(bool);                                       // 0x00577216 slot 86
    virtual void OpenInventoryInternalPC(bool);                                     // 0x00577AC0 slot 87
    virtual void OpenInventoryOld();                                                // 0x00574576 slot 88
    virtual void CloseInventoryInternal(bool);                                      // 0x0057770A slot 89
    virtual void CloseInventoryInternalPC(bool);                                    // 0x005778CA slot 90
#endif
private:
    void AddSoundAction(NUISystem::CComponent*,CCharString);                        // 0x0056F615
    CTCHeroExperience* GetTCHeroExperience();                                       // 0x0056FF3D
    CTCHeroStats* GetTCHeroStats();                                                 // 0x0056FF81
    CTCInventoryAbilities* GetTCInventoryAbilities();                               // 0x0056FFC5
    void AddStatToList(EHeroTrainableStatType,NUISystem::CList*,bool,CCountedPointer<NUISystem::CComponent>*);
    void AddStatToListPC(NUISystem::CComponent*,EHeroTrainableStatType,NUISystem::CList*,bool,CCountedPointer<NUISystem::CComponent>*);
    void AddAbilityToList(EHeroAbility,NUISystem::CList*,bool);
    void AddAbilityToListPC(NUISystem::CComponent*,EHeroAbility,NUISystem::CList*,bool);
    void ConstructCategoryStrengthPC(NUISystem::CList*);                            // 0x005759BF
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PRIVATE
    // Opt-in (chunk 1005): further Ego_r.pdb private members (AAE), out of line in retail.
    void RecheckAvailabilities();                                                   // 0x005726A0
    void ConstructCategoryStrength(NUISystem::CList*);                              // 0x00574885
    CWideString GetXString(long);                                                   // 0x0056EA4E
    void AddMagicCategoryToList(NUISystem::CList*,CWideString,CCharString,NUISystem::CList*,CWideString,CCharString); // 0x0056F69F
    void AddMagicCategoryToListPC(NUISystem::CComponent*,NUISystem::CList*,CWideString,CCharString,NUISystem::CList*,CWideString,CCharString); // 0x0056F8A4
#endif
public:
    std::map<CCharString,unsigned long> TutorialSoundHandles;        // +0x134
    std::map<EHeroTrainableStatType,SExpSpendUndo> UndoableStatBuys; // +0x140
    std::map<EHeroAbility,SExpSpendUndo> UndoableAbilityBuys;        // +0x14c
#ifdef FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
    std::vector<CEnginePrimitiveHandle> ExperiencePrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> ExperienceStrengthPrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> ExperienceSkillPrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> ExperienceWeaponMagicPrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> ExperienceAbilityMagicPrimitiveHandles;
    std::vector<CEnginePrimitiveHandle> ExperiencePureMagicPrimitiveHandles;
#else
    unsigned char ExperiencePrimitiveHandles[0xc];                   // +0x158 vector<CEnginePrimitiveHandle>
    unsigned char ExperienceStrengthPrimitiveHandles[0xc];           // +0x164
    unsigned char ExperienceSkillPrimitiveHandles[0xc];              // +0x170
    unsigned char ExperienceWeaponMagicPrimitiveHandles[0xc];        // +0x17c
    unsigned char ExperienceAbilityMagicPrimitiveHandles[0xc];       // +0x188
    unsigned char ExperiencePureMagicPrimitiveHandles[0xc];          // +0x194
#endif
    bool OpenedExperienceSpending;                                   // +0x1a0
    std::list<CSliderAnimator> Animators;                            // +0x1a4
    std::list<CSliderAnimator>::iterator AnimIt;                     // +0x1a8
    long OrigGeneral;                                                // +0x1ac
    long OrigStrength;                                               // +0x1b0
    long OrigSkill;                                                  // +0x1b4
    long OrigWill;                                                   // +0x1b8
    long statIndicatorPos;                                           // +0x1bc
    long statIndicatorMax;                                           // +0x1c0
    NUISystem::CYesNo* pYesNo;                                       // +0x1c4 (RTTI .?AVCYesNo@NUISystem@@)
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDEVENT
    ExperienceSpendEvent ExperienceSpendAdd;                         // +0x1c8
    ExperienceSpendEvent ExperienceSpendRemove;                      // +0x1d0
#else
    unsigned char ExperienceSpendAdd[0x8];                           // +0x1c8 ExperienceSpendEvent
    unsigned char ExperienceSpendRemove[0x8];                        // +0x1d0 ExperienceSpendEvent
#endif
    NUISystem::CViewport* pViewport;                                 // +0x1d8
    NUISystem::CViewport* pTextViewport;                             // +0x1dc
#ifdef FABLE_RETAIL_VT_CTCINVENTORYEXPERIENCE
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesPool;
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesStats;
    std::vector<ExperienceSpendInfo> ExperienceSpendValuesAbility;
#else
    unsigned char ExperienceSpendValuesPool[0xc];                    // +0x1e0 vector<ExperienceSpendInfo>
    unsigned char ExperienceSpendValuesStats[0xc];                   // +0x1ec
    unsigned char ExperienceSpendValuesAbility[0xc];                 // +0x1f8
#endif
    long ExperienceSpendMagnitude;                                   // +0x204
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_MENULIST
    // Opt-in (chunk 1005, row 0x0056EF2D UpdateMenuScrollButtonsItem): typed as its Ego_r.pdb vector<long> (STLport 12 bytes).
    std::vector<long> MenuDisplayListExperienceItem;                 // +0x208
#else
    unsigned char MenuDisplayListExperienceItem[0xc];                // +0x208 vector<long>
#endif
    bool CreateBecauseOfUndo;                                        // +0x214
    long NumItems;                                                   // +0x218
    bool DestroyEverything;                                          // +0x21c
    NHeroInformationScreens::EScreenType PreviousScreenType;         // +0x220
    std::map<EHeroTrainableStatType,NUISystem::CComponent*> UpgradableStats;   // +0x224
    std::map<EHeroAbility,NUISystem::CComponent*> UpgradableAbilities;         // +0x230
    std::vector<NUISystem::CComponent*> ExpSliders;                  // +0x23c
    std::vector<CCharString> TutorialsPlayed;                        // +0x248
    float AccumFadeTime;                                             // +0x254
    NUISystem::CComponent* PMousePointer;                            // +0x258
    float Counter;                                                   // +0x25c
    long PointsGeneral;                                              // +0x260
    long PointsStrength;                                             // +0x264
    long PointsSkill;                                                // +0x268
    long PointsWill;                                                 // +0x26c
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals the declarations above lack, declaration only (no layout change; the
    // vtable already exists). Slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots;
    // spellings from the Ego_r / FableWin name sets.
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x0057A25D
public:
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VSLOTS3
// agentFAM05 (2026-11-11): retail virtual overrides this declaration lacks, declaration only (no layout change; the vtable exists). Slots from the TLC
// vtable (agentFAM03 proof, re-verified by agentFAM05); spellings from the Ego_r / FableWin name sets. ResetStatIndicatorValues:
// Ego_r.pdb ?ResetStatIndicatorValues@CTCInventoryExperience@@QAEXXZ, out of line at 0x0056E5AB (the landed binding).
public:
    virtual ETCInterfaceType GetInterfaceType() const;  // slot 21, 0x0057A238
public:
    virtual void OnChangeCategory();  // slot 37, 0x0056EC79
    void ResetStatIndicatorValues();  // 0x0056E5AB
public:
#endif // FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VSLOTS3
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_STATINDICATOR_DECL
    // Opt-in (rows 0x0056E5CA, 0x0056EC8C, 0x0056ECCB): ?IncrementStatIndicator@ and ?DecrementStatIndicator@CTCInventoryExperience@@QAEXXZ, in all three PDBs. Declarations only.
public:
    void IncrementStatIndicator();                                         // 0x0056E5CA
    void DecrementStatIndicator();                                         // 0x0056E5DE
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_HISCREEN
// agentFAM13 (2026-11-12): the NHeroInformationScreens::CBase overrides this declaration lacks (the secondary vtable at +0x130,
// slots 0 GetScreenName / 1 GetPlayerMode / 2 GetScreenType / 3 IsInventoryScreen, engine/NHeroInformationScreens_CBase.h);
// spellings from the Ego_r / FableWin name sets. Declaration only (no layout change; the vtable exists).
public:
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
#endif // FABLE_RETAIL_CTCINVENTORYEXPERIENCE_HISCREEN
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_DRAWPREPAREPRIMITIVES
// CX1 link-first opt-in (2026-12-19, row 0x0056F090): Ego_r.pdb 0x005E49C0 + FableWin.pdb 0x023AFEED
// ?DrawPreparePrimitivesForRendering@CTCInventoryExperience@@UAEXABVCEnginePrimitivePrepareInfo@@@Z, the CTCBase slot-11 override
// (public virtual, out of line at 0x0056F090). Declaration only (no layout change; the vtable exists).
public:
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // 11 0x0056F090
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
public:
    void ProcessExperienceAction();
#endif
};
FABLE_STATIC_ASSERT_AT(183, sizeof(CTCInventoryExperience) == 0x270);
#endif
#else
#ifndef FABLE_ENGINE_CTCINVENTORYEXPERIENCE_H
#define FABLE_ENGINE_CTCINVENTORYEXPERIENCE_H
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCInventoryExperience = 0x2d8.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CTCInventoryExperience = 0x270.
// Retail evidence: 2 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct CComponent;
struct CViewport;
struct CYesNo;

#pragma pack(push, 1)
class CTCInventoryExperience {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0xc];                            // +0x0c
    unsigned char _pad_0x18[0x1];                            // +0x18
    unsigned char _pad_0x19[0x3];                            // +0x19
    unsigned char _pad_0x1c[0x4];                            // +0x1c
    unsigned char _pad_0x20[0xc];                            // +0x20
    unsigned char _pad_0x2c[0x4];                            // +0x2c
    unsigned char _pad_0x30[0x4];                            // +0x30
    unsigned char _pad_0x34[0x2];                            // +0x34
    unsigned char _pad_0x36[0x2];                            // +0x36
    unsigned char _pad_0x38[0x4];                            // +0x38
    unsigned char _pad_0x3c[0x4];                            // +0x3c
    unsigned char _pad_0x40[0x4];                            // +0x40
    unsigned char _pad_0x44[0x4];                            // +0x44
    unsigned char _pad_0x48[0x4];                            // +0x48
    unsigned char _pad_0x4c[0x4];                            // +0x4c
    unsigned char _pad_0x50[0x4];                            // +0x50
    unsigned char _pad_0x54[0x4];                            // +0x54
    unsigned char _pad_0x58[0x1];                            // +0x58
    unsigned char _pad_0x59[0x3];                            // +0x59
    unsigned char _pad_0x5c[0x4];                            // +0x5c
    unsigned char _pad_0x60[0x4];                            // +0x60
    unsigned char _pad_0x64[0x1];                            // +0x64
    unsigned char _pad_0x65[0x3];                            // +0x65
    unsigned char _pad_0x68[0x4];                            // +0x68
    unsigned char _pad_0x6c[0x4];                            // +0x6c
    unsigned char _pad_0x70[0x4];                            // +0x70
    unsigned char _pad_0x74[0x4];                            // +0x74
    unsigned char _pad_0x78[0x4];                            // +0x78
    unsigned char _pad_0x7c[0x4];                            // +0x7c
    unsigned char _pad_0x80[0x4];                            // +0x80
    unsigned char _pad_0x84[0x4];                            // +0x84
    unsigned char _pad_0x88[0x2];                            // +0x88
    unsigned char _pad_0x8a[0x2];                            // +0x8a
    unsigned char _pad_0x8c[0x4];                            // +0x8c
    unsigned char _pad_0x90[0x4];                            // +0x90
    unsigned char _pad_0x94[0x24];                           // +0x94
    unsigned char _pad_0xb8[0x4];                            // +0xb8
    unsigned char _pad_0xbc[0x4];                            // +0xbc
    unsigned char _pad_0xc0[0x4];                            // +0xc0
    unsigned char _pad_0xc4[0x4];                            // +0xc4
    unsigned char _pad_0xc8[0x4];                            // +0xc8
    unsigned char _pad_0xcc[0x4];                            // +0xcc
    unsigned char _pad_0xd0[0x4];                            // +0xd0
    unsigned char _pad_0xd4[0x4];                            // +0xd4
    unsigned char _pad_0xd8[0x4];                            // +0xd8
    unsigned char _pad_0xdc[0x4];                            // +0xdc
    unsigned char _pad_0xe0[0x4];                            // +0xe0
    unsigned char _pad_0xe4[0x4];                            // +0xe4
    unsigned char _pad_0xe8[0x4];                            // +0xe8
    unsigned char _pad_0xec[0x4];                            // +0xec
    unsigned char _pad_0xf0[0x4];                            // +0xf0
    unsigned char _pad_0xf4[0x4];                            // +0xf4
    unsigned char _pad_0xf8[0x4];                            // +0xf8
    unsigned char _pad_0xfc[0x4];                            // +0xfc
    unsigned char _pad_0x100[0x4];                           // +0x100
    unsigned char _pad_0x104[0x4];                           // +0x104
    unsigned char _pad_0x108[0x4];                           // +0x108
    unsigned char _pad_0x10c[0x4];                           // +0x10c
    unsigned char _pad_0x110[0x4];                           // +0x110
    unsigned char _pad_0x114[0x4];                           // +0x114
    unsigned char _pad_0x118[0x4];                           // +0x118
    unsigned char _pad_0x11c[0x4];                           // +0x11c
    unsigned char _pad_0x120[0x2];                           // +0x120
    unsigned char _pad_0x122[0x2];                           // +0x122
    unsigned char _pad_0x124[0x4];                           // +0x124
    unsigned char _pad_0x128[0x4];                           // +0x128
    unsigned char _pad_0x12c[0x4];                           // +0x12c
    unsigned char _pad_0x130[0x4];                           // +0x130
    unsigned char TutorialSoundHandles[0xc];                 // +0x134 map<CCharString,unsigned_long,std::less<CCharString>,std::allocator<std::pair<CCharString_const_,unsigned_long>_>_>
    unsigned char UndoableStatBuys[0xc];                     // +0x140 map<EHeroTrainableStatType,SExpSpendUndo,std::less<EHeroTrainableStatType>,std::allocator<std::pair<EHeroTrainableStatType_const_,SExpSpendUndo>_>_>
    unsigned char UndoableAbilityBuys[0xc];                  // +0x14c map<EHeroAbility,SExpSpendUndo,std::less<EHeroAbility>,std::allocator<std::pair<EHeroAbility_const_,SExpSpendUndo>_>_>
    unsigned char ExperiencePrimitiveHandles[0xc];           // +0x158 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char ExperienceStrengthPrimitiveHandles[0xc];   // +0x164 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char ExperienceSkillPrimitiveHandles[0xc];      // +0x170 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char ExperienceWeaponMagicPrimitiveHandles[0xc];  // +0x17c vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char ExperienceAbilityMagicPrimitiveHandles[0xc];  // +0x188 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char ExperiencePureMagicPrimitiveHandles[0xc];  // +0x194 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    bool          OpenedExperienceSpending;                  // +0x1a0
    unsigned char _pad_0x1a1[0x1];                           // +0x1a1
    unsigned char _pad_0x1a2[0x2];                           // +0x1a2
    unsigned char Animators[0x4];                            // +0x1a4 list<CSliderAnimator,std::allocator<CSliderAnimator>_>
    unsigned char AnimIt[0x4];                               // +0x1a8 _List_iterator<std::_List_val<CSliderAnimator,std::allocator<CSliderAnimator>_>_>
    long          OrigGeneral;                               // +0x1ac
    long          OrigStrength;                              // +0x1b0
    long          OrigSkill;                                 // +0x1b4
    long          OrigWill;                                  // +0x1b8
    long          statIndicatorPos;                          // +0x1bc
    long          statIndicatorMax;                          // +0x1c0
    CYesNo*       pYesNo;                                    // +0x1c4
    unsigned char ExperienceSpendAdd[0x8];                   // +0x1c8 ExperienceSpendEvent
    unsigned char ExperienceSpendRemove[0x8];                // +0x1d0 ExperienceSpendEvent
    CViewport*    pViewport;                                 // +0x1d8
    CViewport*    pTextViewport;                             // +0x1dc
    unsigned char ExperienceSpendValuesPool[0xc];            // +0x1e0 vector<CTCInventoryExperience::ExperienceSpendInfo,std::allocator<CTCInventoryExperience::ExperienceSpendInfo>_>
    unsigned char ExperienceSpendValuesStats[0xc];           // +0x1ec vector<CTCInventoryExperience::ExperienceSpendInfo,std::allocator<CTCInventoryExperience::ExperienceSpendInfo>_>
    unsigned char ExperienceSpendValuesAbility[0xc];         // +0x1f8 vector<CTCInventoryExperience::ExperienceSpendInfo,std::allocator<CTCInventoryExperience::ExperienceSpendInfo>_>
    long          ExperienceSpendMagnitude;                  // +0x204
    unsigned char MenuDisplayListExperienceItem[0xc];        // +0x208 vector<long,std::allocator<long>_>
    bool          CreateBecauseOfUndo;                       // +0x214
    unsigned char _pad_0x215[0x3];                           // +0x215
    long          NumItems;                                  // +0x218
    bool          DestroyEverything;                         // +0x21c
    unsigned char _pad_0x21d[0x3];                           // +0x21d
    unsigned char PreviousScreenType[0x4];                   // +0x220 EScreenType
    unsigned char UpgradableStats[0xc];                      // +0x224 map<EHeroTrainableStatType,NUISystem::CComponent_*,std::less<EHeroTrainableStatType>,std::allocator<std::pair<EHeroTrainableStatType_const_,NUISystem::CComponent_*>_>_>
    unsigned char UpgradableAbilities[0xc];                  // +0x230 map<EHeroAbility,NUISystem::CComponent_*,std::less<EHeroAbility>,std::allocator<std::pair<EHeroAbility_const_,NUISystem::CComponent_*>_>_>
    unsigned char ExpSliders[0xc];                           // +0x23c vector<NUISystem::CComponent_*,std::allocator<NUISystem::CComponent_*>_>
    unsigned char TutorialsPlayed[0xc];                      // +0x248 vector<CCharString,std::allocator<CCharString>_>
    float         AccumFadeTime;                             // +0x254
    CComponent*   PMousePointer;                             // +0x258
    float         Counter;                                   // +0x25c
    long          PointsGeneral;                             // +0x260
    long          PointsStrength;                            // +0x264
    long          PointsSkill;                               // +0x268
    long          PointsWill;                                // +0x26c
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_EXTERNALSPEND_DECL
    // Opt-in (kit E4_CALLS_1, row 0x00572672): Ego_r.pdb ?UpdateExternalExperienceSpendStat@CTCInventoryExperience@@QAEXW4EHeroTrainableStatType@@J@Z
    // (public) and ?GetTCHeroExperience@CTCInventoryExperience@@AAEPAVCTCHeroExperience@@XZ (private). Declarations only.
public:
    void UpdateExternalExperienceSpendStat(enum EHeroTrainableStatType stat, long amount);   // 0x00572672
private:
    class CTCHeroExperience* GetTCHeroExperience();          // 0x0056FF3D
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_EXTERNALSPENDABILITY_ONE
    // Opt-in (row 0x00572689): Ego_r.pdb ?UpdateExternalExperienceSpendAbility@CTCInventoryExperience@@QAEXW4EHeroAbility@@J@Z (public) and
    // ?GetTCInventoryAbilities@CTCInventoryExperience@@AAEPAVCTCInventoryAbilities@@XZ (private). Declarations only.
public:
    void UpdateExternalExperienceSpendAbility(enum EHeroAbility ability, long amount);       // 0x00572689
private:
    class CTCInventoryAbilities* GetTCInventoryAbilities();  // 0x0056FFC5
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSACTIONS_ONE
    // Opt-in (rows 0x0057462C / 0x0057463B): FableWin.pdb ?ProcessExperienceActionAdd@CTCInventoryExperience@@QAEXXZ and
    // ?ProcessExperienceActionRemove@CTCInventoryExperience@@QAEXXZ (public). Declarations only.
public:
    void ProcessExperienceActionAdd();                       // 0x0057462C
    void ProcessExperienceActionRemove();                    // 0x0057463B
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSEXPERIENCEACTION_DECL
public:
    void ProcessExperienceAction();
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(325, sizeof(CTCInventoryExperience) == 0x270);
FABLE_STATIC_ASSERT_AT(326, offsetof(CTCInventoryExperience, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(327, offsetof(CTCInventoryExperience, TutorialSoundHandles) == 0x134);
FABLE_STATIC_ASSERT_AT(328, offsetof(CTCInventoryExperience, UndoableStatBuys) == 0x140);
FABLE_STATIC_ASSERT_AT(329, offsetof(CTCInventoryExperience, UndoableAbilityBuys) == 0x14c);
FABLE_STATIC_ASSERT_AT(330, offsetof(CTCInventoryExperience, ExperiencePrimitiveHandles) == 0x158);
FABLE_STATIC_ASSERT_AT(331, offsetof(CTCInventoryExperience, ExperienceStrengthPrimitiveHandles) == 0x164);
FABLE_STATIC_ASSERT_AT(332, offsetof(CTCInventoryExperience, ExperienceSkillPrimitiveHandles) == 0x170);
FABLE_STATIC_ASSERT_AT(333, offsetof(CTCInventoryExperience, ExperienceWeaponMagicPrimitiveHandles) == 0x17c);
FABLE_STATIC_ASSERT_AT(334, offsetof(CTCInventoryExperience, ExperienceAbilityMagicPrimitiveHandles) == 0x188);
FABLE_STATIC_ASSERT_AT(335, offsetof(CTCInventoryExperience, ExperiencePureMagicPrimitiveHandles) == 0x194);
FABLE_STATIC_ASSERT_AT(336, offsetof(CTCInventoryExperience, OpenedExperienceSpending) == 0x1a0);
FABLE_STATIC_ASSERT_AT(337, offsetof(CTCInventoryExperience, Animators) == 0x1a4);
FABLE_STATIC_ASSERT_AT(338, offsetof(CTCInventoryExperience, AnimIt) == 0x1a8);
FABLE_STATIC_ASSERT_AT(339, offsetof(CTCInventoryExperience, OrigGeneral) == 0x1ac);
FABLE_STATIC_ASSERT_AT(340, offsetof(CTCInventoryExperience, OrigStrength) == 0x1b0);
FABLE_STATIC_ASSERT_AT(341, offsetof(CTCInventoryExperience, OrigSkill) == 0x1b4);
FABLE_STATIC_ASSERT_AT(342, offsetof(CTCInventoryExperience, OrigWill) == 0x1b8);
FABLE_STATIC_ASSERT_AT(343, offsetof(CTCInventoryExperience, statIndicatorPos) == 0x1bc);
FABLE_STATIC_ASSERT_AT(344, offsetof(CTCInventoryExperience, statIndicatorMax) == 0x1c0);
FABLE_STATIC_ASSERT_AT(345, offsetof(CTCInventoryExperience, pYesNo) == 0x1c4);
FABLE_STATIC_ASSERT_AT(346, offsetof(CTCInventoryExperience, ExperienceSpendAdd) == 0x1c8);
FABLE_STATIC_ASSERT_AT(347, offsetof(CTCInventoryExperience, ExperienceSpendRemove) == 0x1d0);
FABLE_STATIC_ASSERT_AT(348, offsetof(CTCInventoryExperience, pViewport) == 0x1d8);
FABLE_STATIC_ASSERT_AT(349, offsetof(CTCInventoryExperience, pTextViewport) == 0x1dc);
FABLE_STATIC_ASSERT_AT(350, offsetof(CTCInventoryExperience, ExperienceSpendValuesPool) == 0x1e0);
FABLE_STATIC_ASSERT_AT(351, offsetof(CTCInventoryExperience, ExperienceSpendValuesStats) == 0x1ec);
FABLE_STATIC_ASSERT_AT(352, offsetof(CTCInventoryExperience, ExperienceSpendValuesAbility) == 0x1f8);
FABLE_STATIC_ASSERT_AT(353, offsetof(CTCInventoryExperience, ExperienceSpendMagnitude) == 0x204);
FABLE_STATIC_ASSERT_AT(354, offsetof(CTCInventoryExperience, MenuDisplayListExperienceItem) == 0x208);
FABLE_STATIC_ASSERT_AT(355, offsetof(CTCInventoryExperience, CreateBecauseOfUndo) == 0x214);
FABLE_STATIC_ASSERT_AT(356, offsetof(CTCInventoryExperience, NumItems) == 0x218);
FABLE_STATIC_ASSERT_AT(357, offsetof(CTCInventoryExperience, DestroyEverything) == 0x21c);
FABLE_STATIC_ASSERT_AT(358, offsetof(CTCInventoryExperience, PreviousScreenType) == 0x220);
FABLE_STATIC_ASSERT_AT(359, offsetof(CTCInventoryExperience, UpgradableStats) == 0x224);
FABLE_STATIC_ASSERT_AT(360, offsetof(CTCInventoryExperience, UpgradableAbilities) == 0x230);
FABLE_STATIC_ASSERT_AT(361, offsetof(CTCInventoryExperience, ExpSliders) == 0x23c);
FABLE_STATIC_ASSERT_AT(362, offsetof(CTCInventoryExperience, TutorialsPlayed) == 0x248);
FABLE_STATIC_ASSERT_AT(363, offsetof(CTCInventoryExperience, AccumFadeTime) == 0x254);
FABLE_STATIC_ASSERT_AT(364, offsetof(CTCInventoryExperience, PMousePointer) == 0x258);
FABLE_STATIC_ASSERT_AT(365, offsetof(CTCInventoryExperience, Counter) == 0x25c);
FABLE_STATIC_ASSERT_AT(366, offsetof(CTCInventoryExperience, PointsGeneral) == 0x260);
FABLE_STATIC_ASSERT_AT(367, offsetof(CTCInventoryExperience, PointsStrength) == 0x264);
FABLE_STATIC_ASSERT_AT(368, offsetof(CTCInventoryExperience, PointsSkill) == 0x268);
FABLE_STATIC_ASSERT_AT(369, offsetof(CTCInventoryExperience, PointsWill) == 0x26c);

#endif // FABLE_ENGINE_CTCINVENTORYEXPERIENCE_H
#endif
