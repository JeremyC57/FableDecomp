#ifndef FABLE_ENGINE_CTCINVENTORYQUESTS_H
#define FABLE_ENGINE_CTCINVENTORYQUESTS_H
// CTCInventoryQuests (chunk 1011, rows 0x005FCBE0 / 0x005FDDD0 CTCInventoryMap::ConstructPastQuestsList(PC)): declarations only.
// RTTI .?AVCTCInventoryQuests@@ : NInventory::CTCInventoryBase @0, NHeroInformationScreens::CBase @0x130 (ghidra_out/rtti_bases.tsv),
// the same bases as CTCInventoryMap. Ego_r.pdb sizeof = 0x1B0; the members past the bases are NOT modelled here yet (header debt:
// do not take sizeof or member offsets from this header). Interface type: CTCInventoryQuests::GetInterfaceType 0x00624D60 is
// `mov eax,19h` = TCI_INVENTORY_QUESTS 25; FableWin.pdb ?StatGetInterfaceType@CTCInventoryQuests@@SI?AW4ETCInterfaceType@@XZ.
// QuestScreenType: Ego_r.pdb/FableWin.pdb W4QuestScreenType@@ (global enum, 4 bytes); the enumerator names are not in the
// extracts on disk (values seen: 1 = current quests 0x005FC2D0, 2 = past quests 0x005FCBE0), so none are declared.
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/NHeroInformationScreens_CBase.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
class CThing;
namespace NUISystem { class CComponent; class CList; }
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
class CTCQuestCard;
// Retail opt-in (chunk 882 / H40f, row 0x0061E6D0 ConstructQuestListPC; chunk 4007, row 0x0061B610 ConstructQuestList): the enumerator
// names are in neither PDB name set; these three are descriptive (0 the guild's available quests, OpenInventoryPC 0x006228FD; 1 the
// current quests 0x005FCAA7; 2 the past quests).
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_map.h"
enum QuestScreenType { QUEST_SCREEN_TYPE_AVAILABLE = 0, QUEST_SCREEN_TYPE_CURRENT = 1, QUEST_SCREEN_TYPE_OTHER = 2 };
#else
enum QuestScreenType { };
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#include "engine/CQuestCardItem.h"
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_OPENINVENTORY
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
#endif
class CEnginePrimitiveHandle;
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#include "stlport/fable_map.h"
#include "engine/CIntelligentPointer.h"
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUESTS
#include "engine/CTestQuest.h"
class CEnginePrimitivePrepareInfo;
#endif
class CTCInventoryQuests : public NInventory::CTCInventoryBase, public NHeroInformationScreens::CBase {
public:
#ifdef FABLE_RETAIL_VT_CTCINVENTORYQUESTS
    // Opt-in of the row that stores the class table 0x012585B4: every virtual function as FableWin.pdb lists it for the class, and the constructor.
    // Needs FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS and _QUESTLIST.
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCInventoryQuests();
    virtual void OnKill();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void OnItemSelected(long, bool &);
    virtual void OpenInventory();
    virtual void CloseInventory();
    virtual void OpenInventoryPC();
    virtual void CloseInventoryPC();
    virtual void OnChangeCategory();
    virtual bool IsComponentSerialisable() const;
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
    virtual float GetInitialCategoryRepeatDelay() const;
    virtual float GetContinuedCategoryRepeatDelay() const;
    virtual bool GetInventoryGuildValidity();
    virtual bool GetIsEnabled() const;
    virtual void IncrementQuestCardItemSelection();
    virtual void DecrementQuestCardItemSelection();
    virtual void ProcessButtonAReleased();
    virtual void ProcessButtonBReleased();
    virtual void ProcessButtonYReleased();
    virtual void ProcessButtonWhiteReleased();
    virtual void ProcessInventoryInputUp();
    virtual void ProcessInventoryInputDown();
    virtual void ProcessInventoryInputLeft();
    virtual void ProcessInventoryInputRight();
    virtual bool ProcessQuestActivateAction();
    virtual CWideString GetCategoryNameFromAssociation(CThing *) const;
    CTCInventoryQuests(CThing& thing);                       // 0x0061A420
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_INVENTORY_QUESTS; }
#if defined(FABLE_RETAIL_CTCINVENTORYQUESTS_RESETCATEGORYLIST) && defined(FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22)
    // hand3c opt-in (row 0x00621A20 InitialiseQuestCardList): Ego_r.pdb / FableWin.pdb ?ResetCategoryList@CTCInventoryQuests@@QAEXXZ (Ego_r
    // tc_inventory_quests.obj, 56 bytes; FableWin 0x01F7DC40 = one call to vector<NInventory::CCategory>::clear) with that body; expanded in
    // retail (0x00621A2F..0x00621A5C: __copy 0x00625820, _Destroy 0x005C2A8E, _M_finish store). Needs the typed Categories (PASS22 chain).
    void ResetCategoryList() { Categories.clear(); }
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_GETSELECTEDCATEGORYASSOCIATION
    // NF89 opt-in (q11165..q11167, row 0x0061A040): Ego_r.pdb + FableWin.pdb ?GetSelectedCategoryAssociation@CTCInventoryQuests@@QAEPAVCThing@@XZ
    // (public, non-virtual; outside the MEMBERS block, no layout change), out of line at 0x0061A040 in the CTCInventoryQuests TU. Declaration only.
    CThing* GetSelectedCategoryAssociation();                                                      // 0x0061A040
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSBUTTONBRELEASED
    // DEF39 opt-in (row 0x0061B5F0, F38-2): Ego_r.pdb + FableWin.pdb ?ProcessButtonBReleased@CTCInventoryQuests@@UAEXXZ (public, the override of
    // NInventory::CTCInventoryBase slot 59 ProcessButtonBReleased, vtable 0x012585B4 = 0x0061B5F0) and ?DeactivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ
    // (public, non-virtual, out of line at 0x0061AC60). Declarations only, no layout change. Needs FABLE_RETAIL_CTCINVENTORYBASE_VTABLE.
    virtual void ProcessButtonBReleased();                                                         // 59 0x0061B5F0
    void DeactivateSelectedTestQuest();                                                            // 0x0061AC60
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_BUTTONWHITERELEASED
    // Opt-in (row 0x0061A160): ?ProcessButtonWhiteReleased@CTCInventoryQuests@@UAEXXZ, the slot-67 override (vftable 0x012585B4). Both PDBs; declaration only.
    virtual void ProcessButtonWhiteReleased();                                                     // 67 0x0061A160
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_GETISENABLED
    // Opt-in (row 0x0061A0C0): ?GetIsEnabled@CTCInventoryQuests@@UBE_NXZ, the slot-75 override (vftable 0x012585B4). Both PDBs list it; declaration only, no layout change.
    virtual bool GetIsEnabled() const;                                                             // 75 0x0061A0C0
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_DRAWPREPAREPRIMITIVES
    // CX1 link-first opt-in (2026-12-19, kit INVDRAW_1, row 0x0061B3C0): Ego_r.pdb + FableWin.pdb
    // ?DrawPreparePrimitivesForRendering@CTCInventoryQuests@@UAEXABVCEnginePrimitivePrepareInfo@@@Z, the override of CTCBase slot 11
    // (vtable 0x012585B4 +0x2C = 0x0061B3C0). Declaration only, no layout change.
    virtual void DrawPreparePrimitivesForRendering(const class CEnginePrimitivePrepareInfo& info);       // 11 0x0061B3C0
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
    // Retail opt-in (chunk 1023, row 0x0061A6A0): the slot-4 override ?OnCreate@CTCInventoryQuests@@UAEXXZ (vtable 0x012585B4) and the
    // first members after the NHeroInformationScreens::CBase subobject (+0x130), Ego_r.pdb names and order at the retail offsets the
    // landed ~CTCInventoryQuests 0x0061A500 and OnCreate read (12-byte STLport vectors): the members past QuestCardCount are not
    // modelled yet (no sizeof; retail operator new(0x188) in Alloc 0x004D30A8).
    virtual void OnCreate();                                                                       //  4 0x0061A6A0
    std::vector<CEnginePrimitiveHandle> InventoryQuestCardSelectPrimitiveHandles;                  // +0x134
    std::vector<CQuestCardItem> QuestCardItemList;                                                 // +0x140
    bool IsGuildValid;                                                                             // +0x14c
    bool InventoryScreen;                                                                          // +0x14d
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_OPENINVENTORY
    // Nested opt-in (chunk Q24, row 0x00622A00 OpenInventory; needs FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS and
    // FABLE_RETAIL_CTCINVENTORYBASE_VTABLE): the rest of the Ego_r.pdb member list at the retail offsets (PDB offset - 0x20 past
    // QuestCardCount, as the landed ctor 0x0061A420 / ActivateSelectedTestQuest 0x0061AB30 read them; sizeof 0x188 = Alloc's
    // operator new(0x188)), the slot-30 override ?OpenInventory@CTCInventoryQuests@@UAEXXZ (vtable 0x012585B4 slot 30) and
    // ?InitialiseQuestCardList@CTCInventoryQuests@@QAEXXZ (out of line at 0x00621A20). Ego_r.pdb / FableWin.pdb spellings.
    virtual void OpenInventory();                                                                  // 30 0x00622A00
    void InitialiseQuestCardList();                                                                // 0x00621A20
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_TAKEQUEST_PASS32
    // Ego_r and FableWin, tc_inventory_quests.obj. Called by CManager::Action.
    void TakeQuest(long quest_def_index);
#endif
    long QuestCardCount;                                                                           // +0x150
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSQUESTACTIVATEACTION
    // NF87 opt-in (row 0x006223C0): Ego_r.pdb + FableWin.pdb ?ProcessQuestActivateAction@CTCInventoryQuests@@UAE_NXZ, the override of
    // NInventory::CTCInventoryBase slot 70 (vtable 0x012585B4 +0x118 = 0x006223C0). Needs FABLE_RETAIL_CTCINVENTORYBASE_VTABLE.
    virtual bool ProcessQuestActivateAction();                                                     // 70 0x006223C0
#endif
#if defined(FABLE_RETAIL_CTCINVENTORYQUESTS_OPENINVENTORY) && !defined(FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST) && !defined(FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC)
    // (chunk Q24, row 0x00622A00) the members after QuestCardCount; the QUESTLIST and OPENPC blocks below declare the same list.
    bool Teleport;                                                                                 // +0x154
    bool QuestCardActivatable;                                                                     // +0x155
    bool EnableQuestCardListInitialise;                                                            // +0x156
    bool ActiveTestQuestMode;                                                                      // +0x157
    long TestQuestSelectedIndex;                                                                   // +0x158
    long TestQuestTopIndex;                                                                        // +0x15c
    bool TestQuestShowAll;                                                                         // +0x160
    long TestQuestListSize;                                                                        // +0x164
    NHeroInformationScreens::EScreenType PreviousScreenType;                                       // +0x168
    std::map<CThing*, NUISystem::CComponent*> AvailableQuests;                                     // +0x16c
    std::vector<CIntelligentPointer<CThing> > DisplayQuests;                                       // +0x178
    float AccumFadeTime;                                                                           // +0x184
#endif
#if defined(FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST) && !defined(FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC)
    // (chunk 882 / H40f, row 0x0061E6D0; chunk 4007, row 0x0061B610) the members after QuestCardCount, the same list as the OPENPC
    // block below (Ego_r.pdb names and order at the retail offsets: AvailableQuests +0x16C, `lea ecx,[ebx+16Ch]` insert_unique
    // 0x0061F122; DisplayQuests +0x178, `mov edi,[ebx+17Ch]` 0x0061F15F; PreviousScreenType +0x168; sizeof 0x188 = Alloc's
    // operator new(0x188) 0x004D30A8) without OPENPC's virtual declarations.
    bool Teleport;                                                                                 // +0x154
    bool QuestCardActivatable;                                                                     // +0x155
    bool EnableQuestCardListInitialise;                                                            // +0x156
    bool ActiveTestQuestMode;                                                                      // +0x157
    long TestQuestSelectedIndex;                                                                   // +0x158
    long TestQuestTopIndex;                                                                        // +0x15c
    bool TestQuestShowAll;                                                                         // +0x160
    long TestQuestListSize;                                                                        // +0x164
    NHeroInformationScreens::EScreenType PreviousScreenType;                                       // +0x168
    std::map<CThing*, NUISystem::CComponent*> AvailableQuests;                                     // +0x16c
    std::vector<CIntelligentPointer<CThing> > DisplayQuests;                                       // +0x178
    float AccumFadeTime;                                                                           // +0x184
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
    // Nested opt-in (w22 agent2002, row 0x006224C0 OpenInventoryPC): the rest of the Ego_r.pdb members in order at the retail offsets
    // (STLport map / vector 12 bytes): ActiveTestQuestMode +0x157, PreviousScreenType +0x168, AvailableQuests +0x16C (clear() inline,
    // _M_erase 0x00623560), DisplayQuests +0x178, AccumFadeTime +0x184 (the stores of 0x006224C0; ~CTCInventoryQuests 0x0061A500 and
    // CloseInventoryPC 0x00621720 touch +0x168 / +0x134 / +0x140). Needs stlport/fable_map.h and the retail CIntelligentPointer.
    bool Teleport;                                                                                 // +0x154
    bool QuestCardActivatable;                                                                     // +0x155
    bool EnableQuestCardListInitialise;                                                            // +0x156
    bool ActiveTestQuestMode;                                                                      // +0x157
    long TestQuestSelectedIndex;                                                                   // +0x158
    long TestQuestTopIndex;                                                                        // +0x15c
    bool TestQuestShowAll;                                                                         // +0x160
    long TestQuestListSize;                                                                        // +0x164
    NHeroInformationScreens::EScreenType PreviousScreenType;                                       // +0x168
    std::map<CThing*, NUISystem::CComponent*> AvailableQuests;                                     // +0x16c
    std::vector<CIntelligentPointer<CThing> > DisplayQuests;                                       // +0x178
    float AccumFadeTime;                                                                           // +0x184
    // Ego_r.pdb / FableWin.pdb overrides and members the row calls (vtable 0x012585B4: slot 49 GetInventoryGuildValidity 0x0061A0B0,
    // slot 86 OpenInventoryPC 0x006224C0; the NHeroInformationScreens::CBase slot 3 IsInventoryScreen override is called through the
    // +0x130 base); ?InitialiseQuestCardList@CTCInventoryQuests@@QAEXXZ out of line at 0x00621A20 (Ego_r donor order: CloseInventoryPC,
    // InitialiseQuestCardList, CloseInventory = retail 0x00621720, 0x00621A20, 0x00621C80).
    virtual bool GetInventoryGuildValidity();                                                      // 49 0x0061A0B0
    virtual bool IsInventoryScreen() const;                                                        // CBase slot 3
    virtual void OpenInventoryPC();                                                                // 86 0x006224C0
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_CLOSEINVENTORYPC
    // Opt-in (agent DEF, 2026-12-06, nested; row 0x00635560 CPlayer::UninitModeNavigateInventoryQuestsScreen): FableWin.pdb
    // ?CloseInventoryPC@CTCInventoryQuests@@UAEXXZ, vtable 0x012585B4 slot 87 = 0x00621720 (the slot after OpenInventoryPC; the Uninit row
    // calls `[edx+15Ch]`). Declaration only, no layout change.
    virtual void CloseInventoryPC();                                                               // 87 0x00621720
#endif
    void InitialiseQuestCardList();                                                                // 0x00621A20
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUESTS
    // Nested opt-in (chunk 2016, row 0x0061AD60): Ego_r.pdb 0x005982E0 / FableWin.pdb 0x01F7D530
    // ?GetTestQuestsToDisplay@CTCInventoryQuests@@QAEXAAV?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@@Z (retail 0x0061A8A0, out
    // of line, the bound spelling) and Ego_r.pdb 0x005987B0 ?DrawActiveTestQuests@CTCInventoryQuests@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
    // (retail 0x0061AD60, the next function in donor order; DrawPreparePrimitivesForRendering calls it at 0x0061B518). Declarations only.
    void GetTestQuestsToDisplay(std::vector<CTestQuest>& quests);                                  // 0x0061A8A0
    void DrawActiveTestQuests(const CEnginePrimitivePrepareInfo& info);                            // 0x0061AD60
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_TESTQUEST_ACTIONS
    // Nested opt-in (rows 0x0061A9D0 / 0x0061AA80 / 0x0061AB30 / 0x0061AC60): Ego_r.pdb + FableWin.pdb spellings (tc_inventory_quests.obj),
    // public, non-virtual, out of line. Declarations only.
    void MoveToNextTestQuest();                                                                    // 0x0061A9D0
    void MoveToPreviousTestQuest();                                                                // 0x0061AA80
    void ActivateSelectedTestQuest();                                                              // 0x0061AB30
#ifndef FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSBUTTONBRELEASED
    void DeactivateSelectedTestQuest();                                                            // 0x0061AC60
#endif
#endif
#endif
#endif
#endif
    // Ego_r.pdb / FableWin.pdb ?ConstructQuestList@CTCInventoryQuests@@QAEXABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@PAVCList@NUISystem@@W4QuestScreenType@@1@Z
    void ConstructQuestList(const std::vector<CThing*>& quests, NUISystem::CList* list, QuestScreenType type,
                            NUISystem::CList* parent);                                                     // 0x0061B610
    // Ego_r.pdb / FableWin.pdb ?ConstructQuestListPC@CTCInventoryQuests@@QAEXPAVCComponent@NUISystem@@ABV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@PAVCList@3@W4QuestScreenType@@2@Z
    void ConstructQuestListPC(NUISystem::CComponent* container, const std::vector<CThing*>& quests, NUISystem::CList* list,
                              QuestScreenType type, NUISystem::CList* parent);                             // 0x0061E6D0
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
    // (chunk 4007, row 0x0061B610 ConstructQuestList) Ego_r.pdb / FableWin.pdb
    // ?IsQuestCardAvailable@CTCInventoryQuests@@QBE_NABVCTCQuestCard@@@Z: retail's out-of-line copy is 0x0061A260 (`this` unused,
    // the card by reference, `ret 4`). Inline in retail: both ConstructQuestList rows expand it (0x0061D389..0x0061D3E2 in
    // 0x0061B610). Declaration only; a row that expands it defines the body.
    bool IsQuestCardAvailable(const CTCQuestCard& quest_card) const;                                       // 0x0061A260
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x00624DB0
public:
    virtual void OnChangeCategory();  // slot 37, 0x00624DA0
public:
#endif
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_HISCREEN
// agentFAM13 (2026-11-12): the NHeroInformationScreens::CBase overrides this declaration lacks (the secondary vtable at +0x130,
// slots 0 GetScreenName / 1 GetPlayerMode / 2 GetScreenType / 3 IsInventoryScreen, engine/NHeroInformationScreens_CBase.h);
// spellings from the Ego_r / FableWin name sets. Declaration only (no layout change; the vtable exists).
public:
    virtual CWideString GetScreenName() const;
    virtual EPlayerMode GetPlayerMode() const;
    virtual NHeroInformationScreens::EScreenType GetScreenType() const;
    virtual bool IsInventoryScreen() const;
#endif // FABLE_RETAIL_CTCINVENTORYQUESTS_HISCREEN
#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_CLOSEINVENTORY
// Opt-in (agent DEF2, 2026-12-06; row 0x00621C80): Ego_r.pdb 0x005995F0 / FableWin.pdb 0x01F7DE00 ?CloseInventory@CTCInventoryQuests@@UAEXXZ,
// the override of NInventory::CTCInventoryBase::CloseInventory (slot 31): vtable 0x012585B4 slot 31 = 0x00621C80. Declaration only
// (no layout change; the vtable exists).
public:
    virtual void CloseInventory();                                                                 // 31 0x00621C80
#endif // FABLE_RETAIL_CTCINVENTORYQUESTS_CLOSEINVENTORY
};

#ifdef FABLE_RETAIL_QUEST_UI_SIZE_OWNERS_PASS33
// Link ownership for the quest inventory UI. Include after CAction, CUIState, CList and CText.
// The menu expands these inline expressions, but retained copies are shared size-mode owners.
// 0042BE50 retains a frame and calls both list-base constructors.
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#ifdef _MSC_VER
#pragma optimize("y",off)
#endif
namespace NUISystem {
inline CAction::CAction() : ActionType(UI_ACTION_TYPE_NONE), Valid(true) {}
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
template<> inline void FABLE_FASTCALL CCountedPointer<NUISystem::CAction>::DeleteData(void* data) {delete static_cast<NUISystem::CAction*>(data);}
template<> inline void CCountedPointer<NUISystem::CAction>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline void CCountedPointer<NUISystem::CList>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline void CCountedPointer<NUISystem::CText>::ReleaseData()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CAction>::~CCountedPointer() { ReleaseData(); }
template<> inline CCountedPointer<NUISystem::CList>::~CCountedPointer() { ReleaseData(); }
template<> inline void CCountedPointer<NUISystem::CList>::ShareData(NUISystem::CList* data, CCPPointerInfo* info)
{
    if (Info != info) {
        ReleaseData();
        Data = data;
        Info = info;
        if (Info)
            ++Info->RefCount;
    }
}
template<> inline void CCountedPointer<NUISystem::CText>::ShareData(NUISystem::CText* data, CCPPointerInfo* info)
{
    if (Info != info) {
        ReleaseData();
        Data = data;
        Info = info;
        if (Info)
            ++Info->RefCount;
    }
}
template<> template<> inline void CCountedPointer<NUISystem::CList>::SetStaticCast<NUISystem::CComponent>(const CCountedPointer<NUISystem::CComponent>& other)
{
    ShareData(static_cast<NUISystem::CList*>(other.Data),other.Info);
}
template<> template<> inline void CCountedPointer<NUISystem::CText>::SetStaticCast<NUISystem::CComponent>(const CCountedPointer<NUISystem::CComponent>& other)
{
    ShareData(static_cast<NUISystem::CText*>(other.Data),other.Info);
}
template<> inline void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent* data)
{
    ReleaseData();
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
// STLport map<unsigned long,CUIState> hinted and ordinary insert paths.
// Preserve the ordinary node and iterator types and the shared tree implementation.
namespace std {
typedef pair<const unsigned long,NUISystem::CUIState> StateRecord;
typedef _Rb_tree<unsigned long,StateRecord,_Select1st<StateRecord>,less<unsigned long>,allocator<StateRecord> > StateTree;
typedef _Rb_tree_iterator<StateRecord,_Nonconst_traits<StateRecord> > StateIterator;
template<> inline StateIterator& StateIterator::operator++()
{
    _M_node=_Rb_global_inst::_M_increment(_M_node);
    return *this;
}
template<> inline StateIterator& StateIterator::operator--()
{
    _M_node=_Rb_global_inst::_M_decrement(_M_node);
    return *this;
}
template<> inline _Rb_tree_node<StateRecord>* StateTree::_M_create_node(const StateRecord& x)
{
    _Link_type p=this->_M_header.allocate(1);
    new(static_cast<void*>(&p->_M_value_field)) StateRecord(x);
    return p;
}
template<> inline StateIterator StateTree::_M_insert(_Rb_tree_node_base* raw_x,_Rb_tree_node_base* raw_y,const StateRecord& value,_Rb_tree_node_base* raw_w) {
    _Link_type w=(_Link_type)raw_w;
    _Link_type x=(_Link_type)raw_x;
    _Link_type y=(_Link_type)raw_y;
    _Link_type z;
    if(y==this->_M_header._M_data || (w==0 && (x!=0 || _M_key_compare(_Select1st<StateRecord>()(value),_S_key(y))))) {
        z=_M_create_node(value);
        _S_left(y)=z;
        if(y==this->_M_header._M_data) {_M_root()=z;_M_rightmost()=z;}
        else if(y==_M_leftmost()) _M_leftmost()=z;
    } else {
        z=_M_create_node(value);
        _S_right(y)=z;
        if(y==_M_rightmost()) _M_rightmost()=z;
    }
    _S_parent(z)=y;
    _S_left(z)=0;
    _S_right(z)=0;
    _Rb_global_inst::_Rebalance(z,this->_M_header._M_data->_M_parent);
    ++_M_node_count;
    return iterator(z);
}
template<> inline pair<StateIterator,bool> StateTree::insert_unique(const StateRecord& v) {
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    bool comp=true;
    while(x!=0) {
        y=x;
        comp=_M_key_compare(_Select1st<StateRecord>()(v),_S_key(x));
        x=comp?_S_left(x):_S_right(x);
    }
    iterator j=iterator(y);
    if(comp)
        if(j==begin()) return pair<iterator,bool>(_M_insert(y,y,v),true);
        else --j;
    if(_M_key_compare(_S_key(j._M_node),_Select1st<StateRecord>()(v)))
        return pair<iterator,bool>(_M_insert(x,y,v),true);
    return pair<iterator,bool>(j,false);
}
template<> inline StateIterator StateTree::insert_unique(iterator position,const StateRecord& v) {
    if(position._M_node==this->_M_header._M_data->_M_left) {
        if(size()<=0)
            return insert_unique(v).first;
        if(_M_key_compare(_Select1st<StateRecord>()(v),_S_key(position._M_node)))
            return _M_insert(position._M_node,position._M_node,v);
        else {
            bool comp_pos_v=_M_key_compare(_S_key(position._M_node),_Select1st<StateRecord>()(v));
            if(comp_pos_v==false)
                return position;
            iterator after=position;
            ++after;
            if(after._M_node==this->_M_header._M_data)
                return _M_insert(0,position._M_node,v,position._M_node);
            if(_M_key_compare(_Select1st<StateRecord>()(v),_S_key(after._M_node))) {
                if(_S_right(position._M_node)==0)
                    return _M_insert(0,position._M_node,v,position._M_node);
                else
                    return _M_insert(after._M_node,after._M_node,v);
            }
            else
                return insert_unique(v).first;
        }
    }
    else if(position._M_node==this->_M_header._M_data) {
        if(_M_key_compare(_S_key(_M_rightmost()),_Select1st<StateRecord>()(v)))
            return _M_insert(0,_M_rightmost(),v,position._M_node);
        else
            return insert_unique(v).first;
    }
    else {
        iterator before=position;
        --before;
        bool comp_v_pos=_M_key_compare(_Select1st<StateRecord>()(v),_S_key(position._M_node));
        if(comp_v_pos && _M_key_compare(_S_key(before._M_node),_Select1st<StateRecord>()(v))) {
            if(_S_right(before._M_node)==0)
                return _M_insert(0,before._M_node,v,before._M_node);
            else
                return _M_insert(position._M_node,position._M_node,v);
        }
        else {
            iterator after=position;
            ++after;
            bool comp_pos_v=!comp_v_pos;
            if(!comp_v_pos)
                comp_pos_v=_M_key_compare(_S_key(position._M_node),_Select1st<StateRecord>()(v));
            if((!comp_v_pos) && comp_pos_v &&
               (after._M_node==this->_M_header._M_data || _M_key_compare(_Select1st<StateRecord>()(v),_S_key(after._M_node)))) {
                if(_S_right(position._M_node)==0)
                    return _M_insert(0,position._M_node,v,position._M_node);
                else
                    return _M_insert(after._M_node,after._M_node,v);
            }
            else {
                if(comp_v_pos==comp_pos_v)
                    return position;
                else
                    return insert_unique(v).first;
            }
        }
    }
}
template<> inline StateIterator map<unsigned long,NUISystem::CUIState>::insert(iterator position,const StateRecord& value)
{
    return _M_t.insert_unique(position,value);
}
}
template<> inline CCountedPointer<NUISystem::CAction>::CCountedPointer(NUISystem::CAction* data) : Data(data)
{
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
    else
        Info = 0;
}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif // FABLE_RETAIL_QUEST_UI_SIZE_OWNERS_PASS33

#ifdef FABLE_RETAIL_CTCINVENTORYQUESTS_GETTESTQUESTSTODISPLAY_BODY
// Opt-in (home 0x0061A8A0 and its five callers 0x0061A9D0 / 0x0061AA80 / 0x0061AB30 / 0x0061AC60 / 0x0061AD60; needs ..._TESTQUESTS,
// FABLE_RETAIL_CTESTQUEST_NAMECOMPARE, FABLE_RETAIL_CWORLD_ACTIVETESTQUESTS and FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE): retail's TU
// holds this body and calls it, never expanded (0x0061AA0E, 0x0061AF99). With the body visible VC7.1 knows the caller's local vector is
// not captured. One text for the home and every caller, so each copy is the home's own.
#include "engine/CWorld.h"
#include "engine/CQuestManager.h"
#ifdef _MSC_VER
#pragma auto_inline(off)
__declspec(noinline)
#endif
inline void CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>& quests)
{
    quests = PeekWorld().GetActiveTestQuests();
    std::sort(quests.begin(), quests.end(), CTestQuestNameCompare());
    if (TestQuestShowAll)
        return;
    std::vector<CTestQuest> active;
    for (unsigned long i = 0; i < quests.size(); ++i)
        if (CQuestManager::Get().IsQuestActive(quests[i].QuestName))
            active.push_back(quests[i]);
    quests = active;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
#endif
#endif
