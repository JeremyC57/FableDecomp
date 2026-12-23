// CTCInventoryExperience::CTCInventoryExperience(CThing*) -- builds the CTCInventoryBase and NHeroInformationScreens::CBase bases, stores both vtables, constructs the tutorial-sound / undo / upgradable maps, the primitive-handle and spend vectors and the slider-animator list, and clears the fade time, mouse pointer and the rebuild / undo / opened flags
// Leaf: ??0CTCInventoryExperience@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCInventoryExperience@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCInventoryExperience@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057832D, 322 bytes, `ret 4`. Size TU (`#pragma optimize("s", on)`); the frame pointer
//   comes without `optimize("y", off)` now (DEF40: the list's default allocator argument lives in the argument slot, `lea eax,[ebp+0Bh]`). Vtables 0x0124F11C (primary) and 0x0124F108 (NHeroInformationScreens::CBase at +0x130).
// Callees: CTCInventoryBase::CTCInventoryBase(CThing*) @ 0x005BFF07, NHeroInformationScreens::CBase::CBase @ 0x0066E734
//   (as the landed sibling ctor CTCInventoryStats 0x005CD2A6), the STLport map default ctors @ 0x00579B0A / 0x0057A0E8 /
//   0x0057A106 / 0x0057986E / 0x00579842 (manifest "CDisplayManager::CopyBackBufferToTexture" is propagated) and the
//   list ctor list(const allocator_type&) @ 0x005792BF (manifest "CircularListInitialize").
// Shape: bases, the two vtable stores, the members in declaration order (vectors zeroed inline through ebx); the vector
//   ctor is STLport's (`_Vector_base` + `_STLP_alloc_proxy` end-of-storage built from the allocator) -- with three plain
//   zeroing initialisers the next map ctor's `lea ecx` is scheduled ahead of the last vector's stores; the allocator
//   has a user ctor (else the list's default-argument temporary is zeroed with `stosb`); the three
//   flags DestroyEverything, CreateBecauseOfUndo, OpenedExperienceSpending are cleared in the body, in that order.
// Layout: Ego_r.pdb member order with the retail 12-byte STLport maps/vectors and the 4-byte list (Animators +0x1A4 and
//   AnimIt +0x1A8 as read by GlobalUpdate 0x0056FC5D; the spend vectors +0x1E0/+0x1EC/+0x1F8 as the landed
//   UpdateExperienceSpendLevelUp 0x005721FA). The PDB header is flattened with debug 16-byte containers, so not used.
// Port (agent DEF37, 2026-12-07, R36-2 follow-up): UpgradableAbilities +0x230 is the STLport map<EHeroAbility, NUISystem::CComponent*>
//   of stlport/fable_map.h (Ego_r.pdb member type; FableWin.pdb ctor spelling, the self of 0x00579842), its constructor declared as an
//   explicit specialization (no COMDAT here); was the made-up CAbilityComponentMap. The other four maps and the list keep their row-local
//   stand-ins until their constructors' selves are ported (tutorial-sound / stat-undo / ability-undo / stat-component maps, the list).
// Port (agent DEF38, 2026-12-07, after runs/mt): the other four maps are their Ego_r.pdb member types on stlport/fable_map.h, each
//   constructor an explicit-specialization declaration (the selves runs/mt gives 0x00579B0A / 0x0057A0E8 / 0x0057A106 / 0x0057986E):
//   map<CCharString, unsigned long> TutorialSoundHandles, map<EHeroTrainableStatType, SExpSpendUndo> UndoableStatBuys, map<EHeroAbility,
//   SExpSpendUndo> UndoableAbilityBuys, map<EHeroTrainableStatType, NUISystem::CComponent*> UpgradableStats (was CTutorialSoundMap /
//   CStatUndoMap / CAbilityUndoMap / CStatComponentMap, made up); CCharString is fable_string.h's. The CBase vftable's slot 0 is the
//   override GetScreenName() const (Ego_r + FableWin ?GetScreenName@CTCInventoryExperience@@UBE?AVCWideString@@XZ, the self of
//   0x0056EEF6), declared on the row-local CBase model and the class (was a shared `v00` that emitted the made-up this-adjustor thunk
//   ?v00@CTCInventoryExperience@@WBDA@AEXXZ). The list keeps its stand-in (0x005792BF HELD). Narrow (R37-2): the row-local
//   CTCInventoryBase / CBase / CTCInventoryExperience models stay.
// Port (agent DEF39, 2026-12-07, F38-3 first half): the secondary base is the shared engine/NHeroInformationScreens_CBase.h
//   (_ORIGINAL_MEMBERS_PASS22: both PDBs' CBase with its four virtuals and the out-of-line CBase() 0x0066E734), and the class declares
//   the other three CBase overrides (Ego_r + FableWin ?GetPlayerMode@CTCInventoryExperience@@UBE?AW4EPlayerMode@@XZ 0x0056E593,
//   ?GetScreenType@CTCInventoryExperience@@UBE?AW4EScreenType@NHeroInformationScreens@@XZ 0x0056E597, ?IsInventoryScreen@CTCInventoryExperience@@UBE_NXZ
//   0x0057A260, each the target's landed self), so the emitted CBase vftable 0x0124F108 has retail's four slots (was 1, RETAIL_LONGER).
//   The primary table keeps its narrow one-slot model (`v00`, F38-3 second half: HELD).
// Port (agent DEF40, 2026-12-07, F38-3 / F39-2 second half): the primary table's one slot is the virtual destructor (both bases and the
//   class declare `virtual ~...();`, the class's out of line at 0x0057846F), so slot 0 is `??_ECTCInventoryExperience@@UAEPAXI@Z` as in
//   retail (vtmi slot 0 OK) and the made-up undefined ?v00@CTCInventoryExperience@@UAEXXZ goes. The TU's `#pragma optimize("y", off)` is
//   dropped: the ctor keeps retail's frame without it (leaf bytes and relocations unchanged), and the ??_G COMDAT the vftable pulls in is
//   frameless and identical to retail 0x0057A28B (push esi / call ~CTCInventoryExperience / test [esp+8],1 / operator delete / ret 4).
//   DEF39's probe (x/ie3) kept the pragma, which framed the ??_G. The rest of the primary table stays narrow (R39-1 debt: 12 of its slot
//   owners still carry stand-in or split selves).
// Port (agent DEF39, 2026-12-07): Animators +0x1A4 / AnimIt +0x1A8 are their Ego_r.pdb types std::list<CSliderAnimator> / its iterator
//   (stlport/fable_containers.h, engine/CSliderAnimator.h); the list constructor is an explicit-specialization declaration (the self 0x005792BF
//   gets in this run), so the made-up CAnimatorList / CAnimatorIterator models and their ??0CAnimatorList binder go.
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
#include "engine/EHeroTrainableStatType.h"
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CWideString; enum EPlayerMode; enum ETCInterfaceType;
namespace NHeroInformationScreens { enum EScreenType; }
struct SExpSpendUndo;                                   // Ego_r.pdb global record (named only: the map constructors are declarations)
namespace NUISystem { class CComponent; }
template<> std::map<CCharString, unsigned long>::map();                                        // 0x00579B0A
template<> std::map<EHeroTrainableStatType, SExpSpendUndo>::map();                             // 0x0057A0E8
template<> std::map<EHeroAbility, SExpSpendUndo>::map();                                       // 0x0057A106
template<> std::map<EHeroTrainableStatType, NUISystem::CComponent*>::map();                    // 0x0057986E
template<> std::map<EHeroAbility, NUISystem::CComponent*>::map();                              // 0x00579842
#pragma optimize("s", on)
class CThing;
struct CComponent;
struct CViewport;
struct CYesNo;

#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_ORIGINAL_MEMBERS_PASS22
#include "engine/NHeroInformationScreens_CBase.h"                  // vtable 0x0123A3E0: slots 0..2 pure, 3 IsInventoryScreen; CBase() 0x0066E734


template <class T> struct CAllocator { CAllocator() { } };
template <class V, class A> struct CAllocProxy : A {      // STLport _STLP_alloc_proxy
    V _M_data;
    CAllocProxy(const A& a, V p) : A(a), _M_data(p) { }
};
template <class T> struct CVectorBase {                     // STLport _Vector_base
    T* _M_start;
    T* _M_finish;
    CAllocProxy<T*, CAllocator<T> > _M_end_of_storage;
    CVectorBase(const CAllocator<T>& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0) { }
};
template <class T> struct CVector : CVectorBase<T> {        // STLport vector (release: 0xc bytes)
    explicit CVector(const CAllocator<T>& a = CAllocator<T>()) : CVectorBase<T>(a) { }
};
#include "engine/CSliderAnimator.h"
template<> std::list<CSliderAnimator>::list(const std::allocator<CSliderAnimator>&);   // 0x005792BF
class CEnginePrimitiveHandle { public: long Handle; };
struct ExperienceSpendEvent { bool enable; bool initiate; long time; };
struct ExperienceSpendInfo { long currentSpend; long initialSpend; long levelUpSpend; };

class CTCInventoryExperience : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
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
 public:
    std::map<CCharString, unsigned long> TutorialSoundHandles;              // +0x134
    std::map<EHeroTrainableStatType, SExpSpendUndo> UndoableStatBuys;       // +0x140
    std::map<EHeroAbility, SExpSpendUndo> UndoableAbilityBuys;              // +0x14C
    CVector<CEnginePrimitiveHandle> ExperiencePrimitiveHandles;             // +0x158
    CVector<CEnginePrimitiveHandle> ExperienceStrengthPrimitiveHandles;     // +0x164
    CVector<CEnginePrimitiveHandle> ExperienceSkillPrimitiveHandles;        // +0x170
    CVector<CEnginePrimitiveHandle> ExperienceWeaponMagicPrimitiveHandles;  // +0x17C
    CVector<CEnginePrimitiveHandle> ExperienceAbilityMagicPrimitiveHandles; // +0x188
    CVector<CEnginePrimitiveHandle> ExperiencePureMagicPrimitiveHandles;    // +0x194
    bool OpenedExperienceSpending;                                          // +0x1A0
    std::list<CSliderAnimator> Animators;                                   // +0x1A4
    std::list<CSliderAnimator>::iterator AnimIt;                            // +0x1A8
    long OrigGeneral;                                                       // +0x1AC
    long OrigStrength;                                                      // +0x1B0
    long OrigSkill;                                                         // +0x1B4
    long OrigWill;                                                          // +0x1B8
    long statIndicatorPos;                                                  // +0x1BC
    long statIndicatorMax;                                                  // +0x1C0
    CYesNo* pYesNo;                                                         // +0x1C4
    ExperienceSpendEvent ExperienceSpendAdd;                                // +0x1C8
    ExperienceSpendEvent ExperienceSpendRemove;                             // +0x1D0
    CViewport* pViewport;                                                   // +0x1D8
    CViewport* pTextViewport;                                               // +0x1DC
    CVector<ExperienceSpendInfo> ExperienceSpendValuesPool;                 // +0x1E0
    CVector<ExperienceSpendInfo> ExperienceSpendValuesStats;                // +0x1EC
    CVector<ExperienceSpendInfo> ExperienceSpendValuesAbility;              // +0x1F8
    long ExperienceSpendMagnitude;                                          // +0x204
    CVector<long> MenuDisplayListExperienceItem;                            // +0x208
    bool CreateBecauseOfUndo;                                               // +0x214
    long NumItems;                                                          // +0x218
    bool DestroyEverything;                                                 // +0x21C
    long PreviousScreenType;                                                // +0x220 EScreenType
    std::map<EHeroTrainableStatType, NUISystem::CComponent*> UpgradableStats;   // +0x224
    std::map<EHeroAbility, NUISystem::CComponent*> UpgradableAbilities;     // +0x230
    CVector<CComponent*> ExpSliders;                                        // +0x23C
    CVector<CCharString> TutorialsPlayed;                                   // +0x248
    float AccumFadeTime;                                                    // +0x254
    CComponent* PMousePointer;                                              // +0x258
    float Counter;                                                          // +0x25C
    long PointsGeneral;                                                     // +0x260
    long PointsStrength;                                                    // +0x264
    long PointsSkill;                                                       // +0x268
    long PointsWill;                                                        // +0x26C
    CTCInventoryExperience(CThing& thing);
};

CTCInventoryExperience::CTCInventoryExperience(CThing& thing)
    : CTCInventoryBase(thing), AccumFadeTime(0.0f), PMousePointer(0)
{
    DestroyEverything = false;
    CreateBecauseOfUndo = false;
    OpenedExperienceSpending = false;
}