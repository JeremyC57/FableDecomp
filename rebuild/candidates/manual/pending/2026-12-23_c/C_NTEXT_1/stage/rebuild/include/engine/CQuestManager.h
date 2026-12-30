#ifndef FABLE_ENGINE_CQUESTMANAGER_H
#define FABLE_ENGINE_CQUESTMANAGER_H
#ifdef FABLE_RETAIL_CQUESTMANAGER
// Retail branch (chunk 729, rows 0x005FF190 / 0x00603000 CTCInventoryMap::CreateMapMarkers / CreateMiniMapMarkers): the
// polymorphic retail class. RTTI/PDB: CQuestManager : CTBaseSingletonNoDefaultAlloc<CQuestManager> (Ego_r.pdb
// ??_G?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@UAEPAXI@Z; the singleton's PClass is 0x013B89FC, landed
// FindQuestsForActiveRegion 0x005FD0F0), vptr +0x00; the members of the generated default below at the same retail offsets,
// with ActiveQuestCards (+0x5C) typed: Ego_r.pdb list<CIntelligentPointer<CThing> > (PDB +0x88; STLport list = 4 bytes) and
// the inline accessor ?GetActiveQuestCards@CQuestManager@@QBEABV?$list@V?$CIntelligentPointer@VCThing@@@@...@std@@XZ
// (Ego_r.pdb + FableWin.pdb; CreateMapMarkers copies the list it returns: `mov esi,[0x013B89FC]; add esi,5Ch`, then the
// list copy constructor's _M_insert_dispatch 0x00618100). Other members stay opaque storage.
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE_ONE
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDFEATCARD_ONE
class CCharString;
#endif
class CCharString;
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
class CPersistContext;
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#include "engine/C2DCoordI.h"
class CScriptInfo;class CScriptBase;class CScriptDataBase;class CRegion;
#endif
#if defined(FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK) || defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK)   // e01: also for ACTIVEQUEST_REGIONLOCK
class CRegion;
#ifdef FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "stlport/fable_algorithm.h"
#else
namespace std {
// STLport 4.6 _algobase.c: the random-access __find (out of line in retail: 0x004B74E0 for const CRegion* const*, __fastcall);
// declared only (a row that needs VC7.1 to see it writes no memory defines the body in its TU) and _algobase.h find.
template <class _RandomAccessIter, class _Tp>
_RandomAccessIter __fastcall __find(_RandomAccessIter __first, _RandomAccessIter __last, const _Tp& __val,
                                    const random_access_iterator_tag&);
template <class _InputIter, class _Tp>
inline _InputIter find(_InputIter __first, _InputIter __last, const _Tp& __val) {
    return __find(__first, __last, __val, random_access_iterator_tag());
}
}
#endif
#endif
#include "fable_string.h"
#ifdef FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#include "engine/CScriptInfo.h"
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
// Nested opt-in (chunk 795): the members LoadGameState(CStringParser&) touches. NQuestManager::CRuntimeQuestPersistence has no
// header: Ego_r.pdb / FableWin.pdb ?LoadFromGameStateScript@CRuntimeQuestPersistence@NQuestManager@@QAEXAAVCCharString@@@Z (retail
// 0x004B5080, landed), class key V (pdb_class_keys.tsv), retail size 0x20 (+0x0C .. +0x2C of CQuestManager; contents opaque here).
#include "engine/CArray.h"
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "engine/CVectorMap.h"
#include "stlport/fable_map.h"
#endif
class CWorld;
class CStringParser;
namespace NQuestManager {
class CRuntimeQuestPersistence {
public:
    void LoadFromGameStateScript(CCharString& text);         // 0x004B5080
#ifdef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
    // Nested opt-in (chunk Q25, row 0x004B5EE0 SaveGameState(CCharString&)): Ego_r.pdb / FableWin.pdb
    // ?SetQuestScriptPersistScript@CRuntimeQuestPersistence@NQuestManager@@QAEXABVCCharString@@0@Z (retail 0x004B4E30) and
    // ?SaveToGameStateScript@CRuntimeQuestPersistence@NQuestManager@@QAEXAAVCCharString@@@Z (retail 0x004AF450). Declarations only.
    void SetQuestScriptPersistScript(const CCharString& quest_name, const CCharString& script);   // 0x004B4E30
    void SaveToGameStateScript(CCharString& text);           // 0x004AF450
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
    // (wf1, row 0x004B4260, for the same-TU body of ActivateQuests 0x004B3CE0) the two CVectorMaps typed: retail 0x10 bytes each;
    // Ego_r.pdb CVectorMap<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo, CKeyPairCompareLess<..> > (LowerBound
    // 0x004B97D0). GetQuestScriptPersistScript (Ego_r.pdb ?GetQuestScriptPersistScript@CRuntimeQuestPersistence@NQuestManager@@QBEPBVCCharString@@ABV3@@Z)
    // is expanded in ActivateQuests (0x004B3E99..0x004B3EE0: Find on the map at +0, `add esi,8` = the pair's +8); its twin
    // GetQuestMasterDataPersistScript is out of line at 0x004B27F0 (map at +0x10, same +8). CPersistInfo's members and the two map
    // names are Ego_r.pdb's (struct_layouts_egor.tsv: CPersistInfo 8 0 QuestName / 8 4 PersistScript; CRuntimeQuestPersistence
    // PersistScripts / MasterDataPersistScripts; Ego_r's maps are 0x14, retail's 0x10 -- offsets follow retail).
    class CPersistInfo {
    public:
        CCharString QuestName;                               // +0x00 (pair +4; Ego_r.pdb)
        CCharString PersistScript;                           // +0x04 (pair +8; Ego_r.pdb)
#ifdef FABLE_RETAIL_CQUESTMANAGER_PERSISTINFO_SETTERS
        // NF82 opt-in (rows 0x004B4E30 / 0x004B4F30, the two persist-script setters): FableWin.pdb
        // ??0CPersistInfo@CRuntimeQuestPersistence@NQuestManager@@QAE@ABVCCharString@@0@Z and ??0CPersistInfo@..@@QAE@XZ; inline in retail
        // (each setter copy-constructs the two strings into a local, 0x004B4E7E / 0x004B4F7E, after the inline Find).
        CPersistInfo() { }
        CPersistInfo(const CCharString& quest_name, const CCharString& persist_script) : QuestName(quest_name), PersistScript(persist_script) { }
#endif
    };
    const CCharString* GetQuestScriptPersistScript(const CCharString& quest_name) const
    {
        CVectorMap<CCharString, CPersistInfo>::const_iterator it = PersistScripts.Find(quest_name);
        if (it != PersistScripts.end())
            return &it->second.PersistScript;
        return 0;
    }
    const CCharString* GetQuestMasterDataPersistScript(const CCharString& quest_name) const;   // 0x004B27F0
#ifdef FABLE_RETAIL_CQUESTMANAGER_CLEARQUESTPERSISTSCRIPT
    // NF85 opt-in (row 0x004B39B0 CQuestManager::ClearQuestPersistScript): Ego_r.pdb / FableWin.pdb
    // ?ClearPersistScript@CRuntimeQuestPersistence@NQuestManager@@QAEXABVCCharString@@@Z (Ego_d.pdb: this, quest_name; one call), inline
    // in retail: PersistScripts' EraseFromKey. Needs FABLE_RETAIL_CVECTORMAP_ERASEFROMKEY.
    void ClearPersistScript(const CCharString& quest_name) { PersistScripts.EraseFromKey(quest_name); }
#endif
#ifdef FABLE_RETAIL_NQUESTMANAGER_CRUNTIMEQUESTPERSISTENCE_CLEAR
    // NF87 opt-in (row 0x004B41F0): Ego_r.pdb / FableWin.pdb ?Clear@CRuntimeQuestPersistence@NQuestManager@@QAEXXZ (Ego_d.pdb: this only,
    // four calls in its 49-byte /Od body), out of line in retail; its one caller is LoadFromGameStateScript 0x004B5080. Declaration only.
    void Clear();
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_PERSISTINFO_SETTERS
    // NF82 opt-in: Ego_r.pdb 0x004BA540 / 0x004BA660 and FableWin.pdb ?SetQuestScriptPersistScript@CRuntimeQuestPersistence@NQuestManager@@
    // QAEXABVCCharString@@0@Z (retail 0x004B4E30, map at +0) and ?SetQuestMasterDataPersistScript@..@@QAEXABVCCharString@@0@Z (retail
    // 0x004B4F30, map at +0x10). SetQuestScriptPersistScript is also declared by the SAVEGAMESTATE block above.
#ifndef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
    void SetQuestScriptPersistScript(const CCharString& quest_name, const CCharString& persist_script);   // 0x004B4E30
#endif
    void SetQuestMasterDataPersistScript(const CCharString& quest_name, const CCharString& persist_script);   // 0x004B4F30
#endif
private:
    CVectorMap<CCharString, CPersistInfo> PersistScripts;       // +0x00 (Ego_r.pdb)
    CVectorMap<CCharString, CPersistInfo> MasterDataPersistScripts;   // +0x10 (Ego_r.pdb)
#else
private:
    unsigned char _pad_0x00[0x20];
#endif
};
}
#endif
class CQuestManager : public CTBaseSingletonNoDefaultAlloc<CQuestManager> {
#ifdef FABLE_RETAIL_CQUESTMANAGER_SETMOSTRECENTVALIDUSEDTARGET
public:
    // Opt-in (row 0x0084B1C0): FableWin.pdb ?SetMostRecentValidUsedTarget@CQuestManager@@QAEXPAVCThing@@@Z. Declaration only; types the member
    // PMostRecentValidUsedTarget of the plain branch below, no layout change.
    void SetMostRecentValidUsedTarget(CThing* target);                  // 0x0084B1C0
    CThing* GetMostRecentValidUsedTarget() const { return PMostRecentValidUsedTarget.Get(); }   // FableWin.pdb; retail has it in place (row 0x00891610)
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_DAYORNIGHTONLYSTRING
public:
    // Opt-in (row 0x00702B10): public const in Ego_r.pdb and FableWin.pdb. Declaration only, no layout change.
    CCharString GetDayOrNightOnlyStringFromFullSectionName(const CCharString& sectionName) const;   // 0x004AF350
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ATTACHENTITIES
public:
    // Opt-in (row 0x004B26B0): Ego_r.pdb / FableWin.pdb ?AttachExistingScriptedEntitiesToScript@CQuestManager@@QAEXAAVCScriptBase@@@Z
    // (public). Declaration only: no layout change.
    void AttachExistingScriptedEntitiesToScript(class CScriptBase& script);   // 0x004B26B0
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ONDEACTIVATEENTITY
public:
    // Opt-in (agent BEH53, row 0x005252B0): Ego_r.pdb 0x004B5100 / FableWin.pdb 0x01C5DD30
    // ?OnDeactivateEntity@CQuestManager@@QAEXAAVCThing@@_N@Z (retail 0x004AFB00, landed). Declaration only.
    void OnDeactivateEntity(CThing& thing, bool levelUnloading);        // 0x004AFB00
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE
public:
    // Per-TU opt-in (row 0x004B1670), declaration only: ?AddAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@0_N@Z.
#ifndef FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE_ONE
    void AddAvailableQuestCardType(const CCharString& def_name, const CCharString& script_name, bool replayable);   // 0x004B1670
#endif
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_AVAILABLEQUESTCARDTYPES
public:
    // Opt-in (PLAN7 Q1, row 0x00891490 CGameScriptInterface::RemoveQuestCardFromGuild): Ego_r.pdb / FableWin.pdb
    // ?GetAvailableQuestCardDefNameFromScriptName@CQuestManager@@QBEABVCCharString@@ABV2@@Z (retail 0x004AF670) and
    // ?RemoveAvailableQuestCardType@CQuestManager@@QAEXABVCCharString@@@Z (retail 0x004B02F0). Declarations only, no layout change.
    const CCharString& GetAvailableQuestCardDefNameFromScriptName(const CCharString& script_name) const;   // 0x004AF670
    void RemoveAvailableQuestCardType(const CCharString& def_name);                                         // 0x004B02F0
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ONREGIONLOADED
public:
    // Opt-in (Account B, row 0x00500540 CWorldMap::LoadRegion): Ego_r.pdb 0x004B5200 and FableWin.pdb 0x01C5E290
    // ?OnRegionLoaded@CQuestManager@@QAEXABVCCharString@@@Z. Declaration only, no layout change.
    void OnRegionLoaded(const class CCharString& region_name);
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_CREATUREGENERATIONDURINGSCRIPT
public:
    // Opt-in (NF433, row 0x00892D70 CGameScriptInterface::SetCreatureGeneratorsEnabledDuringScript): Ego_r.pdb / FableWin.pdb
    // ?SetCreatureGenerationEnabledDuringScript@CQuestManager@@QAEXABVCCharString@@_N@Z, out of line in retail at 0x004B3810 (landed; the
    // row's tail jump with the singleton's PClass word 0x013B89FC in ecx). Declaration only, no layout change.
    void SetCreatureGenerationEnabledDuringScript(const class CCharString& script_name, bool enabled);   // 0x004B3810
private:
#endif
#ifdef FABLE_RETAIL_EXPRESSION_INIT_PASS29
public: void SetExpressionPerformed(const CCharString&);
private:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_CTOR_PASS23
 // Both original PDB PUBLICs: original three-reference constructor.
public: CQuestManager(class CWorld&,class CScriptInfoManager&,class CGameScriptInterface&);
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE_CONTEXT
public:
    // Opt-in (chunk 2052, row 0x0049F4C0 CWorld::SaveGameStateInternal): Ego_r.pdb ?SaveGameState@CQuestManager@@QAEXAAVCPersistContext@@@Z,
    // out of line at 0x004B64E0 (called on [0x013B89FC], the singleton). Declaration only.
    void SaveGameState(CPersistContext& context);                       // 0x004B64E0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTCARDS
    // NF87 opt-in (row 0x006223C0 CTCInventoryQuests::ProcessQuestActivateAction): Ego_r.pdb + FableWin.pdb
    // ?ActivateFeatCard@CQuestManager@@QAE_NPAVCThing@@@Z (0x004B1590) and ?ActivateQuestCard@CQuestManager@@QAE_NPAVCThing@@_N@Z (0x004B4AA0),
    // out of line in retail; parameter names from Ego_d.pdb (pquest_card, load_res). Declarations only.
public:
    bool ActivateFeatCard(CThing* pquest_card);                         // 0x004B1590
    bool ActivateQuestCard(CThing* pquest_card, bool load_res);         // 0x004B4AA0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_RESETPOSITIONOFALLQUESTCARDS
    // Opt-in (B12B run 12, row 0x00524290 CThingManager::SaveGameState): Ego_r.pdb / FableWin.pdb ?ResetPositionOfAllQuestCards@CQuestManager@@QAEXXZ
    // (FableWin 0x01C5E710), out of line in retail at 0x004AFCA0 (`mov ecx,[0x013B89FC] ; call`, 0x0052436F). Declaration only.
public:
    void ResetPositionOfAllQuestCards();                                // 0x004AFCA0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE_CONTEXT
    // Opt-in (chunk 2052, row 0x004A21F0): Ego_r.pdb ?LoadGameState@CQuestManager@@QAEXAAVCPersistContext@@@Z (0x004B6380) and
    // ?DeactivateAllQuests@CQuestManager@@QAEXXZ (0x004B4450), out of line. Declarations only.
public:
    void LoadGameState(CPersistContext& context);                       // 0x004B6380
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    virtual ~CQuestManager();
#endif
    void DeactivateAllQuests();                                         // 0x004B4450
#endif
public:
#ifdef FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
    // Ego_r 004B8660, FableWin 01C52A50; retail 004B2CA0, with a set reference.
    void GetActiveQuestSectionNames(std::set<CCharString>&) const;
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_SETQUESTCARDOBJECTIVE
    // Opt-in (account C, row 0x00896A30 CGameScriptInterface::SetQuestCardObjective): Ego_r.pdb / FableWin.pdb
    // ?SetQuestCardObjective@CQuestManager@@QAE_NABVCCharString@@000@Z, out of line at 0x004B0D30. Declaration only.
    bool SetQuestCardObjective(const CCharString& quest_name, const CCharString& objective, const CCharString& region_1, const CCharString& region_2);   // 0x004B0D30
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEEXCLUSIVEQUESTNAME_ONE
    // Ego_r.pdb / FableWin.pdb ?GetActiveExclusiveQuestName@CQuestManager@@QBEABVCCharString@@XZ (row 0x004B0540). Declaration only.
    const CCharString& GetActiveExclusiveQuestName() const;
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_CARDFROMSCRIPTNAME
    // Opt-in (account C, the same row; not together with _FAILUREBOOKKEEP or _BOASTUI, which declare it too): both PDBs, 0x004B0C80.
    CThing* GetActiveQuestCardFromScriptName(const CCharString& script_name) const;   // 0x004B0C80
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISQUESTACTIVE
    // Retail opt-in (chunk 2016, row 0x0061AD60): Ego_r.pdb 0x004B4930 / FableWin.pdb 0x01C53CE0 ?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z,
    // out of line in retail at 0x004AF610 (called on the singleton's PClass object word 0x013B89FC, 0x0061B103). Declaration only.
    bool IsQuestActive(const CCharString& name) const;                   // 0x004AF610
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATETESTQUESTCARD
    // Opt-in (row 0x0061AB30 CTCInventoryQuests::ActivateSelectedTestQuest): Ego_r.pdb 0x004BA340 / FableWin.pdb 0x01C57850
    // ?ActivateTestQuestCard@CQuestManager@@QAE_NABVCCharString@@0@Z, out of line in retail at 0x004B4C50. Declaration only.
public:
    bool ActivateTestQuestCard(const CCharString& quest_name, const CCharString& card_def_name);   // 0x004B4C50
#if !defined(FABLE_RETAIL_CQUESTMANAGER_CLEARQUESTPERSISTSCRIPT) && !defined(FABLE_RETAIL_QUEST_MANAGER_DEACTIVATE)
    // Same row: Ego_r.pdb / FableWin.pdb ?ClearQuestPersistScript@CQuestManager@@QAEXABVCCharString@@@Z (0x004B39B0). Declaration only.
    void ClearQuestPersistScript(const CCharString& quest_name);                                   // 0x004B39B0
#endif
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUEST
    // Retail opt-in (agentC25, row 0x007EF200 CTCCarriedActionUseExpression::OnActionUse): Ego_r.pdb ?ActivateQuest@CQuestManager@@QAE_NABVCCharString@@_N1@Z,
    // out of line at 0x004B4A10 (push <load> ; push 0 ; push <name> ; mov ecx,[0x013B89FC] ; call). Declaration only; parameters as ActivateMultipleQuests.
public:
    bool ActivateQuest(const CCharString& quest_name, bool game_script, bool load_resources);   // 0x004B4A10
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
    // Original Ego_r complete nested type2c092 and FableWin donor020ed41c.
    class CActiveQuest {
    public:long GetID()const{return ID;}
#ifdef FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
        // FableWin 01C50510; retail accesses the CCharString member at +0x30.
        const CCharString& GetSerialisationSectionName() const { return QuestName; }
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26
        // FableWin 0x01C5B430 and Ego_d quest_manager.obj, native +0x24.
        void SetPersistent(bool persistent) { Persistent = persistent; }
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_CONTAINSREGION
        // NF66 opt-in (row 0x004B11A0 IsRegionStartOfRegionLockingMode): Ego_r.pdb / FableWin.pdb
        // ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z, called out of line in that TU (0x004AFD80). Declaration only.
        bool ContainsRegion(const class CRegion& region) const;              // 0x004AFD80
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
        // e01 opt-in (row 0x004B01B0 IsRegionValidInRegionLockingMode, on the full record): the REGIONLOCK block's inline ContainsAnyRegions /
        // GetRegions (same bodies; expanded in that row: the by-value copy malloc / memmove / free). Ego_d quest_manager.obj lists both right
        // after the row. ContainsRegion is a function of quest_manager.cpp (2867-2874 in FableWin.pdb): with _CONTAINSREGION it is only declared,
        // and its home 0x004AFD80 stands in the unit of 0x004B01B0. The inline body is left for 0x004B3860 and 0x004B3A20, which do not call it.
#ifndef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_CONTAINSREGION
        bool ContainsRegion(const CRegion& region) const { return std::find(Regions.begin(), Regions.end(), &region) != Regions.end(); }
#endif
        bool ContainsAnyRegions() const { return !Regions.empty(); }
        const std::vector<const CRegion*> GetRegions() const { return Regions; }
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_ADDPREGION
        // Opt-in (row 0x004B3860): Ego_r.pdb 0x004B6920 / FableWin.pdb 0x01C5FDE0. Declaration only.
        void AddPRegion(const CRegion* region);              // 0x004B3860
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
        // Retail opt-in (Codex pass20): both PDBs and native004b29d4 use QuestName+0x30.
        const CCharString& GetName()const{return QuestName;}
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
        // (wf1, for the same-TU body of ActivateQuests 0x004B3CE0) Ego_r.pdb ??0CActiveQuest@CQuestManager@@QAE@JABVCCharString@@ABVCScriptInfo@@
        // PAVCScriptBase@@PAVCScriptDataBase@@_N@Z (out of line, retail 0x004B0310), ??0CActiveQuest@CQuestManager@@QAE@JABVCCharString@@_N@Z
        // (expanded in ActivateQuests 0x004B4084..0x004B40B0: ID, zeroes, Persistent = true, LoadedResources, QuestName; MarkerPosition
        // left alone), ??1CActiveQuest@CQuestManager@@QAE@XZ (0x004B9B90) and ?LoadFromGameState@CActiveQuest@CQuestManager@@QAEXABVCCharString@@@Z
        // (expanded: `mov ecx,[quest+8] ; test ecx,ecx ; je ; push script ; call CScriptBase::LoadGameState`, 0x004B3FF9).
        CActiveQuest(long id, const CCharString& quest_name, const CScriptInfo& script_info, CScriptBase* script,
                     CScriptDataBase* script_data, bool loaded_resources);   // 0x004B0310
        CActiveQuest(long id, const CCharString& quest_name, bool loaded_resources)
            : ID(id), PScriptInfo(0), Persistent(true), LoadedResources(loaded_resources), QuestName(quest_name) { }
        ~CActiveQuest();                                     // 0x004B9B90
        void LoadFromGameState(const CCharString& script) { if (PScript.Data) PScript->LoadGameState(script); }
#endif
#if defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR) && !defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS)
        // Add-only opt-in (N3 S1_QM1, row 0x004B9B90 ~CActiveQuest): Ego_r.pdb + FableWin.pdb ??1CActiveQuest@CQuestManager@@QAE@XZ,
        // out of line in retail at 0x004B9B90 (the ACTIVATEMULTIPLEQUESTS block above declares the same destructor). Declaration only.
        ~CActiveQuest();                                     // 0x004B9B90
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
        // NF67 opt-in (round 7, row 0x008D3DD0 CGameScriptThing::MsgGetThingsKilled): FableWin.pdb ?HasScript@CActiveQuest@CQuestManager@@QBE_NXZ
        // and ?GetScript@CActiveQuest@CQuestManager@@QBEAAVCScriptBase@@XZ, inline in retail (0x008D3E10 `mov ecx,[eax+8] ; test ecx,ecx`, then the
        // script's +0x2C read in place). Bodies only; no layout change. Needs CScriptBase complete for GetScript's callers only.
        bool HasScript() const { return PScript.Data != 0; }
        CScriptBase& GetScript() const { return *PScript; }
#endif
    private:
        long ID;
        const CScriptInfo* PScriptInfo;
        CCountedPointer<CScriptBase> PScript;
        std::vector<const CRegion*> Regions;
        C2DCoordI MarkerPosition;
        bool Persistent,LoadedResources;
        CCountedPointer<CScriptDataBase> PScriptData;
        CCharString QuestName;
#ifdef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
        // (chunk Q25) CQuestManager::SaveGameState 0x004B5EE0 reads PScriptInfo +4, PScript +8, Persistent +0x24, PScriptData +0x28 and
        // QuestName +0x30 in place (no accessor of these in either PDB): the owner is a friend.
        friend class CQuestManager;
#endif
    };
#ifdef FABLE_RETAIL_CQUESTMANAGER_GETACTIVEQUESTFROMSCRIPTNAME
    // NF56 opt-in (rows 0x004AF5B0 and its caller 0x004B11A0): FableWin.pdb 0x01C516E0 / Ego_r.pdb 0x004B48E0
    // ?GetActiveQuestFromScriptName@CQuestManager@@QBEPAVCActiveQuest@1@ABVCCharString@@@Z on the full nested CActiveQuest of
    // FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST (the REGIONLOCK block declares the same member on its partial nested record). Declaration only.
    CActiveQuest* GetActiveQuestFromScriptName(const CCharString& name) const;    // 0x004AF5B0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISACTIVEQUESTINREGION
    // Opt-in (row 0x004AFDD0): Ego_r.pdb 0x004B4D50 ?IsActiveQuestInRegion@CQuestManager@@QBE_NABVCRegion@@@Z (FableWin.pdb too). Declaration only.
    bool IsActiveQuestInRegion(const CRegion& region) const;             // 0x004AFDD0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK
    // e01: Ego_r.pdb / FableWin.pdb ?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z (retail 0x004B01B0). Declaration only.
    bool IsRegionValidInRegionLockingMode(const CRegion& region) const;
#endif
#ifndef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
    // (chunk Q25: the SAVEGAMESTATE row uses the LOADGAMESTATE layout, which has no PQuestCurrentlyRunning member)
    CActiveQuest* GetPActiveQuest()const{return PQuestCurrentlyRunning;}
#endif
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_STARTSCREEN
    // Nested opt-in (chunk 1010b, row 0x00896B60 CGameScriptInterface::KickOffQuestStartScreen): Ego_r.pdb / FableWin.pdb
    // ?OnQuestStartScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z, out of line in retail at 0x004B2FE0 (`ret 4`, returns
    // `mov al,1` / false; adds the quest name to the between-start-and-finish-screens list once; called by
    // KickOffQuestStartScreen 0x00896BD9 and the quest completion UI 0x005E7619). The landed row and catalog call it
    // AddActivatedQuestName, a name in neither PDB (NAME_FIXES.tsv). Declaration only: no layout change.
    bool OnQuestStartScreenDisplayed(const CCharString& questName);      // 0x004B2FE0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
    // Opt-in (rows 0x004B7630, 0x004B8330): the element of Objectives, 12 bytes; Ego_r.pdb and FableWin.pdb, with the enumerators; copy and destructor are
    // compiler-generated in both.
    class CObjective {
    public:
        enum ECompletionStatus { QUEST_NOT_COMPLETED = 0, QUEST_COMPLETED = 1, QUEST_FAILED = 2 };
        CWideString       Name;                              // +0x0
        unsigned long     Index;                             // +0x4
        ECompletionStatus CompletionStatus;                  // +0x8
    };
#endif
    // Chunk 732 (row 0x004B05C0 TransferBoasts): the nested boast record. Ego_r.pdb layout CBoast (32 bytes): ID +0, Cost +4,
    // Reward +8, ScriptName +0xC, Text +0x10, Title +0x14, Evil +0x18, Failed +0x19, Completed +0x1A, GroupIndex +0x1C; nested
    // in CQuestManager (Ego_r ??0CBoast@CQuestManager@@QAE@ABV01@@Z, `V` key). The default constructor is inline in retail
    // (TransferBoasts 0x004B094A..0x004B0978: ScriptName, Text, Title, then Failed / Completed / GroupIndex zeroed; ID, Cost,
    // Reward and Evil left alone); the copy constructor is out of line (0x004B73A0).
    class CBoast {
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
    // Original Ego_r full CBoast: data private, public accessors; native node payload32 bytes.
    private:
#else
    public:
#endif
        long        ID;                                      // +0x00
        long        Cost;                                    // +0x04
        long        Reward;                                  // +0x08
        CCharString ScriptName;                              // +0x0c
        CWideString Text;                                    // +0x10
        CWideString Title;                                   // +0x14
        bool        Evil;                                    // +0x18
        bool        Failed;                                  // +0x19
        bool        Completed;                               // +0x1a
        long        GroupIndex;                              // +0x1c
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
    public:
#endif
        CBoast() : Failed(false), Completed(false), GroupIndex(0) {}   // FableWin ??0CBoast@CQuestManager@@QAE@XZ (inline in retail)
        CBoast(const CBoast& other);                         // 0x004B73A0 ??0CBoast@CQuestManager@@QAE@ABV01@@Z
        // FableWin.pdb accessors (no Ego_r copy: inline in retail; TransferBoasts expands them). SetScriptName takes the
        // string by value (?SetScriptName@CBoast@CQuestManager@@QAEXVCCharString@@@Z): retail copies the loaded name into the
        // parameter's temporary and assigns from its re-taken address (0x004B0965..0x004B0997).
        long GetID() const { return ID; }                    // ?GetID@CBoast@CQuestManager@@QBEJXZ
        long GetCost() const { return Cost; }                // ?GetCost@CBoast@CQuestManager@@QBEJXZ
        long GetReward() const { return Reward; }            // ?GetReward@CBoast@CQuestManager@@QBEJXZ
        long GetGroupIndex() const { return GroupIndex; }    // ?GetGroupIndex@CBoast@CQuestManager@@QBEJXZ
        const CCharString& GetScriptName() const { return ScriptName; }   // ?GetScriptName@CBoast@CQuestManager@@QBEABVCCharString@@XZ
        const CWideString& GetText() const { return Text; }  // ?GetText@CBoast@CQuestManager@@QBEABVCWideString@@XZ
        const CWideString& GetTitle() const { return Title; }   // ?GetTitle@CBoast@CQuestManager@@QBEABVCWideString@@XZ
        bool IsEvil() const { return Evil; }                 // ?IsEvil@CBoast@CQuestManager@@QBE_NXZ
        bool IsFailed() const { return Failed; }             // ?IsFailed@CBoast@CQuestManager@@QBE_NXZ
        bool IsCompleted() const { return Completed; }       // ?IsCompleted@CBoast@CQuestManager@@QBE_NXZ
        void SetID(long id) { ID = id; }                     // ?SetID@CBoast@CQuestManager@@QAEXJ@Z
        void SetScriptName(CCharString script_name) { ScriptName = script_name; }   // ?SetScriptName@CBoast@CQuestManager@@QAEXVCCharString@@@Z
        void SetAsFailed() { Failed = true; }                // ?SetAsFailed@CBoast@CQuestManager@@QAEXXZ
        void SetAsCompleted() { Completed = true; }          // ?SetAsCompleted@CBoast@CQuestManager@@QAEXXZ
    };
#ifdef FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
    // Retail opt-in (Codex pass18): both PDB exact public by-value signatures, native004af7a0/004afe20/004b1a80.
    CBoast* GetBoast(long,CCharString);
    void RemoveBoast(long,CCharString);
    void SetBoastAsMade(long,CCharString);
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
    // Retail opt-in (Codex pass20): Ego_r/FableWin leaves and donor01c4c490/01c589f0.
    void PostBoastTransfer();
#ifdef FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
    // Retail opt-in (Codex pass20): both original PDB types and donor01c57120.
    class CQuestCard {public:CCharString DefName,ScriptName;bool Replayable;long FeatIndex;};
    void RemoveAvailableQuestCardType(const CCharString&);
    void SetQuestCardsNeedUpdating(bool value){QuestCardsNeedUpdating=value;}
#ifdef FABLE_RETAIL_CQUESTMANAGER_QUESTCARDTYPES
    // Nested opt-in (hand3c3, row 0x0077D5B0 CTCHeroCentre::FrameUpdate): FableWin.pdb / Ego_d.pdb
    // ?GetAvailableQuestCardTypes@CQuestManager@@QBEABV?$list@VCQuestCard@CQuestManager@@V?$allocator@VCQuestCard@CQuestManager@@@std@@@std@@XZ
    // and ?GetQuestCardsNeedUpdating@CQuestManager@@QBE_NXZ, inline in retail (the row takes the address of AvailableQuestCardTypes
    // +0x58 and tests the byte +0x8F in place, 0x0077D6FB..0x0077D706 and 0x0077D69C..0x0077D6A7). No layout change.
    const std::list<CQuestCard>& GetAvailableQuestCardTypes() const { return AvailableQuestCardTypes; }
    bool GetQuestCardsNeedUpdating() const { return QuestCardsNeedUpdating; }
#endif
    bool OnQuestFinishScreenDisplayed(const CCharString&);
    CThing* GetActiveQuestCardFromScriptName(const CCharString&)const;
    void RemoveActiveQuestCardAndMakeAvailableAgain(const CCharString&,bool);
#endif
    void GetAcceptedBoastsForScript(const CCharString&,std::list<CBoast>&)const;
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_PODIUM
    // Both original complete classes and module309 named calls; accessors expanded in00813D00.
    unsigned long GetFrameBoastsLastUpdated()const{return FrameBoastsLastUpdated;}
    const std::list<CBoast>& GetBoasts()const{return Boasts;}
#endif
    const std::list<CIntelligentPointer<CThing> >& GetActiveQuestCards() const { return ActiveQuestCards; }
    const std::list<CIntelligentPointer<CThing> >& GetCompletedQuestCards() const { return CompletedQuestCards; }
#ifdef FABLE_RETAIL_CQUESTMANAGER_ANYQUEST_LOCKSTART
    // Opt-in (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad): Ego_r.pdb ?IsAnyQuestActive@CQuestManager@@QBE_NXZ (retail 0x004B1080) and
    // ?IsRegionStartOfRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z (retail 0x004B11A0): both called on the quest manager at 0x004A4623 /
    // 0x004A466D (Ego_r donor order IsAnyQuestActive 0x004B55B0 .. IsRegionStartOfRegionLockingMode 0x004B5710). Declarations only.
    bool IsAnyQuestActive() const;                                       // 0x004B1080
    bool IsRegionStartOfRegionLockingMode(const class CRegion&) const;   // 0x004B11A0
#endif // FABLE_RETAIL_CQUESTMANAGER_ANYQUEST_LOCKSTART
    // Ego_r.pdb / FableWin.pdb ?TransferBoasts@CQuestManager@@QAEXAAVCPersistContext@@@Z (retail 0x004B05C0).
    void TransferBoasts(CPersistContext& context);
    // Chunk 734 (row 0x004A5A40 CWorld::UpdateFrame): Ego_r.pdb / FableWin.pdb ?Update@CQuestManager@@QAEXXZ (retail 0x004B4490, landed).
    void Update();                                           // 0x004B4490
#ifdef FABLE_RETAIL_CQUESTMANAGER_COMPLETE_PASS26
    // Ego_r and FableWin public signatures, native 0x004B1D30 and 0x004B0AA0.
    bool SetQuestAsCompleted(const CCharString&, bool, bool, bool);
    void RemoveActiveQuestCard(const CCharString&);
#endif
    // Chunk 734 (row 0x004A5E90 CWorld::AutoLoadRespawn): Ego_r.pdb / FableWin.pdb ?IsBetweenQuestStartAndFinishScreens@CQuestManager@@QBE_NXZ.
    bool IsBetweenQuestStartAndFinishScreens() const;        // 0x004AF290
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES
    // Opt-in (rows 0x004B1110, 0x00891870): all three PDBs, public. Declaration only: no layout change.
    bool IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const;   // 0x004B1110
#endif
    // Chunk 734 (row 0x004A0D90 CWorld::LoadQuestsFromFile): Ego_r.pdb / FableWin.pdb ?RegisterQuest@CQuestManager@@QAEXABVCCharString@@@Z.
    void RegisterQuest(const CCharString& name);             // 0x004B2850
#ifdef FABLE_RETAIL_CQUESTMANAGER_PREPAREQUESTSWHENFINALQUESTISCOMPLETED
    // Opt-in (NF108 2026-11-19, row 0x004AF270): Ego_r.pdb / FableWin.pdb ?PrepareQuestsWhenFinalQuestIsCompleted@CQuestManager@@QAEXXZ
    // (out of line in retail at 0x004AF270; CGameScriptInterface::PrepareQuestsWhenFinalQuestIsCompleted 0x00892F30 tail-jumps there with
    // the quest manager singleton in ecx). Declaration only.
    void PrepareQuestsWhenFinalQuestIsCompleted();           // 0x004AF270
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_FAILALLACTIVEQUESTS
    // NF166 opt-in (round 10, q5000; row 0x00891520): Ego_r.pdb ?FailAllActiveQuests@CQuestManager@@QAEXXZ (landed self Leaf of 0x004B2AD0;
    // CGameScriptInterface::FailAllActiveQuests 0x00891520 tail-jumps there with the quest manager singleton in ecx). Declaration only.
    void FailAllActiveQuests();                              // 0x004B2AD0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_FAILQUEST
    // Nested opt-in (chunk 1011, row 0x006061B0 CTCInventoryMap::FrameUpdate): Ego_r.pdb
    // ?SetQuestAsFailed@CQuestManager@@QAE_NABVCCharString@@_NABVCWideString@@1@Z (out of line, 0x004B2280) and the public
    // ?DeactivateQuest@CQuestManager@@QAEXABVCCharString@@K@Z (0x004B43D0; the private CCountedPointer<CActiveQuest> overload is
    // another function). Parameter names descriptive. Declarations only.
    bool SetQuestAsFailed(const CCharString& quest_name, bool a, const CWideString& text, bool b);   // 0x004B2280
    void DeactivateQuest(const CCharString& quest_name, unsigned long frames);                       // 0x004B43D0
#endif
#if defined(FABLE_RETAIL_CQUESTMANAGER_DEACTIVATEQUEST_PRIVATE) && defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST) && !(defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS) && defined(FABLE_RETAIL_QUEST_MANAGER_DEACTIVATE))
    // Add-only opt-in (N3 S1_QM2, row 0x004B43D0 DeactivateQuest(const CCharString&, unsigned long)): Ego_r.pdb + FableWin.pdb
    // ?DeactivateQuest@CQuestManager@@AAEXV?$CCountedPointer@VCActiveQuest@CQuestManager@@@@K@Z, the private overload out of line at
    // 0x004B3A20 (the QUEST_MANAGER_DEACTIVATE block declares the same member inside the ACTIVATEMULTIPLEQUESTS layout). Declaration only.
private:
    void DeactivateQuest(CCountedPointer<CActiveQuest> quest, unsigned long reason);                 // 0x004B3A20
public:
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_SETQUESTWORLDMAPOFFSET
    // Add-only opt-in (N3 S1_QM2, row 0x004AF6D0): Ego_r.pdb + FableWin.pdb
    // ?SetQuestWorldMapOffset@CQuestManager@@QAEXABVCCharString@@ABVC2DCoordI@@@Z, out of line in retail at 0x004AF6D0. Declaration only.
    void SetQuestWorldMapOffset(const CCharString& quest_name, const class C2DCoordI& offset);       // 0x004AF6D0
#endif
#if defined(FABLE_RETAIL_CQUESTMANAGER_GETREGISTEREDQUESTFROMINDEX) && defined(FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE)
    // Add-only opt-in (S1_QM2, row 0x004AF3C0): Ego_r.pdb + FableWin.pdb ?GetRegisteredQuestFromIndex@CQuestManager@@QBEABVCCharString@@J@Z,
    // out of line in retail at 0x004AF3C0 (needs the typed RegisteredQuestNames of the SAVEGAMESTATE layout). Declaration only.
    const CCharString& GetRegisteredQuestFromIndex(long index) const;                                // 0x004AF3C0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_BOASTUI
#if defined(FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK) || defined(FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE)
#error FABLE_RETAIL_CQUESTMANAGER_BOASTUI is not combined with the REGIONLOCK / LOADGAMESTATE layouts yet
#endif
    // Nested opt-in (chunk 890, row 0x0056AD40 CTCBoastUI::Activate): the nested active-quest record's head (Ego_r.pdb CActiveQuest:
    // ID +0, PScriptInfo +4 (CScriptInfo*), PScript +8 (CCountedPointer<CScriptBase>), Regions +0x10 ...; the rest is not needed here)
    // with the FableWin.pdb inline accessors ?HasScript@CActiveQuest@CQuestManager@@QBE_NXZ and
    // ?GetScriptInfo@CActiveQuest@CQuestManager@@QBEABVCScriptInfo@@XZ (no Ego_r.pdb copies; Activate tests [quest+8] and reads
    // [quest+4] in place, 0x0056AE10 / 0x0056AE18), the typed ActiveQuests list (+0x38, after RegisteredQuestNames +0x2C) with
    // FableWin.pdb ?GetActiveQuests@CQuestManager@@QBEABV?$list@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@...@std@@XZ (inline:
    // `mov eax,[edi+38h]` / `add edi,38h`, 0x0056ADFE), and the two out-of-line members Activate calls:
    // ?GetBoastsForScript@CQuestManager@@QBEXABVCCharString@@AAV?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@@Z
    // (Ego_r 0x004B74C0, FableWin 0x01C58B10; retail 0x004B19F0) and
    // ?GetActiveQuestCardFromScriptName@CQuestManager@@QBEPAVCThing@@ABVCCharString@@@Z (Ego_r 0x004B5440, FableWin 0x01C512B0; retail
    // 0x004B0C80). The layout below replaces only the default branch's opaque +0x04 .. +0x5C bytes (same offsets).
    class CActiveQuest {
    public:
        bool HasScript() const { return PScript.Data != 0; }
        const CScriptInfo& GetScriptInfo() const { return *PScriptInfo; }
    private:
        long                         ID;                     // +0x00
        CScriptInfo*                 PScriptInfo;            // +0x04
        CCountedPointer<CScriptBase> PScript;                // +0x08
    };
    const std::list<CCountedPointer<CActiveQuest> >& GetActiveQuests() const { return ActiveQuests; }
    void GetBoastsForScript(const CCharString& script_name, std::list<CBoast>& boasts) const;   // 0x004B19F0
    CThing* GetActiveQuestCardFromScriptName(const CCharString& script_name) const;            // 0x004B0C80
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_COMPLETIONUI
    // Nested opt-in (chunk 795, row 0x005E78F0 CTCQuestCompletionUI::GlobalUpdate): Ego_r.pdb / FableWin.pdb spellings of the three
    // landed members it calls (?AreAllBoastsProcessed@CQuestManager@@QBE_NAAVCCharString@@@Z 0x004AF9C0,
    // ?GetIndexFromRegisteredQuest@CQuestManager@@QBEJABVCCharString@@@Z 0x004AF740,
    // ?RemoveAcceptedBoastsForScript@CQuestManager@@QAEXVCCharString@@@Z 0x004B0030). Declarations only.
    bool AreAllBoastsProcessed(CCharString& script_name) const;  // 0x004AF9C0
    long GetIndexFromRegisteredQuest(const CCharString& name) const;   // 0x004AF740
    void RemoveAcceptedBoastsForScript(CCharString script_name); // 0x004B0030
    // FableWin.pdb ?GetQuestBoasts@CQuestManager@@QAEAAV?$list@VCBoast@CQuestManager@@...@std@@XZ, the only non-const list<CBoast>&
    // accessor (GetBoasts is const): inline in retail, the row walks and erases AcceptedBoasts +0x6C in place (0x005E7CAC).
    std::list<CBoast>& GetQuestBoasts() { return AcceptedBoasts; }
#ifdef FABLE_RETAIL_CQUESTMANAGER_REGIONSTARTED
    // Nested opt-in (chunk 882, row 0x0061E6D0 CTCInventoryQuests::ConstructQuestListPC): Ego_r.pdb 0x004B5810 / FableWin.pdb 0x01C55840
    // ?IsActiveQuestStartedInRegion@CQuestManager@@QBE_NABVCCharString@@@Z, out of line in retail at 0x004B1270. Declaration only.
    bool IsActiveQuestStartedInRegion(const CCharString& region_name) const;   // 0x004B1270
#endif
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
    // Nested opt-in (chunk 763, row 0x004B01B0 IsRegionValidInRegionLockingMode): the nested active-quest record
    // (Ego_r.pdb / FableWin.pdb ?ContainsRegion@CActiveQuest@CQuestManager@@QBE_NABVCRegion@@@Z: `V` key, nested) with its
    // region list at +0x10 (vector<const CRegion*>; the row reads _M_start +0x10 / _M_finish +0x14). ContainsRegion,
    // ContainsAnyRegions and GetRegions (by value: ?GetRegions@CActiveQuest@CQuestManager@@QBE?BV?$vector@PBVCRegion@@...)
    // are expanded in the row (the find is a direct call of std::__find 0x004B74E0, the copy a malloc / memmove / free).
    class CActiveQuest {
    public:
        bool ContainsRegion(const CRegion& region) const {
            return std::find(Regions.begin(), Regions.end(), &region) != Regions.end();
        }
        bool ContainsAnyRegions() const { return !Regions.empty(); }
        const std::vector<const CRegion*> GetRegions() const { return Regions; }
    private:
        unsigned char _pad_0x00[0x10];                       // +0x00 ID, PScriptInfo, PScript (CCountedPointer<CScriptBase>)
        std::vector<const CRegion*> Regions;                 // +0x10
    };
    // FableWin.pdb ?GetActiveQuestFromScriptName@CQuestManager@@QBEPAVCActiveQuest@1@ABVCCharString@@@Z (retail 0x004AF5B0).
    CActiveQuest* GetActiveQuestFromScriptName(const CCharString& name) const;    // 0x004AF5B0
    // Ego_r.pdb / FableWin.pdb ?IsRegionValidInRegionLockingMode@CQuestManager@@QBE_NABVCRegion@@@Z (retail 0x004B01B0).
    bool IsRegionValidInRegionLockingMode(const CRegion& region) const;
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
    // Nested opt-in (chunk 795, row 0x004B5500 LoadGameState(CStringParser&)): the nested quest-card type record. FableWin.pdb
    // ??0CQuestCard@CQuestManager@@QAE@ABVCCharString@@0_N@Z / ...0J@Z / ??1CQuestCard@CQuestManager@@QAE@XZ / the copy ctor
    // ??0CQuestCard@CQuestManager@@QAE@ABV01@@Z (`V` key, nested); Ego_r list<CQuestManager::CQuestCard> (AvailableQuestCardTypes).
    // Retail layout (LoadGameState's list node, malloc(0x18) = 8 + 16): two CCharStrings +0x0 / +0x4, a bool +0x8, a long +0xC.
    // Both constructors are inline in retail: the members are default-constructed, then assigned in the body (0x004B5670..0x004B56B0:
    // two CCharString() calls, two operator= calls, the byte, then the long). Member names are descriptive (no nested layout in
    // the PDB dumps): the (name, name, bool) form stores -1 in the long, the (name, name, long) feat form stores false in the bool.
    class CQuestCard {
    public:
        CCharString DefName;                                 // +0x00
        CCharString ScriptName;                              // +0x04
        bool        Flag;                                    // +0x08
        long        FeatIndex;                               // +0x0c
        CQuestCard(const CCharString& def_name, const CCharString& script_name, bool flag)
        {
            DefName = def_name;
            ScriptName = script_name;
            Flag = flag;
            FeatIndex = -1;
        }
        CQuestCard(const CCharString& def_name, const CCharString& script_name, long feat_index)
        {
            DefName = def_name;
            ScriptName = script_name;
            Flag = false;
            FeatIndex = feat_index;
        }
    };
    // Ego_r.pdb / FableWin.pdb ?ActivateMultipleQuests@CQuestManager@@QAE_NABV?$CArray@VCCharString@@@@_N1@Z (retail 0x004B4260).
    bool ActivateMultipleQuests(const CArray<CCharString>& quest_names, bool game_script, bool load_resources);   // arg2 -> CActivateQuestInfo::GameScript (+8), arg3 -> LoadResources (+9)
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
    // Opt-in (wf1, row 0x004B4260 ActivateMultipleQuests): the nested activation record (Ego_r.pdb CQuestManager::CActivateQuestInfo,
    // 12 bytes: QuestName +0, PScriptInfo +4, GameScript +8, LoadResources +9; ??0CActivateQuestInfo@CQuestManager@@QAE@ABVCCharString@@
    // PBVCScriptInfo@@_N2@Z, inline in retail), ScriptInfoManager typed at +0x78, and the two callees:
    // ?IsQuestRegistered@CQuestManager@@QBE_NABVCCharString@@@Z (0x004B00C0) and the private
    // ?ActivateQuests@CQuestManager@@AAEXABV?$CArray@VCActivateQuestInfo@CQuestManager@@@@@Z (0x004B3CE0).
    class CActivateQuestInfo {
    public:
        CCharString  QuestName;                              // +0x0
        CScriptInfo* PScriptInfo;                            // +0x4
        bool         GameScript;                             // +0x8
        bool         LoadResources;                          // +0x9
        CActivateQuestInfo(const CCharString& quest_name, const CScriptInfo* script_info, bool game_script, bool load_resources)
            : QuestName(quest_name), PScriptInfo((CScriptInfo*)script_info), GameScript(game_script), LoadResources(load_resources) { }
    };
    bool IsQuestRegistered(const CCharString& name) const;   // 0x004B00C0
    // The callees of ActivateQuests (its real body sits ahead of ActivateMultipleQuests in the row's TU, as in the retail source file):
    // Ego_r.pdb ?IsQuestActive@CQuestManager@@QBE_NABVCCharString@@@Z (0x004AF610), ?GetIndexFromRegisteredQuest@CQuestManager@@QBEJABVCCharString@@@Z
    // (0x004AF740), and the private ?GetMasterScriptDataForScript@CQuestManager@@AAEPAVCScriptDataBase@@ABVCScriptInfo@@@Z (0x004AFA10),
    // ?LoadMasterScriptDataFromGameState@CQuestManager@@AAEXAAVCScriptDataBase@@ABVCCharString@@@Z (0x004B3760),
    // ?LoadResourcesForQuests@CQuestManager@@AAEXABV?$CArray@VCCharString@@@@@Z (0x004B2510).
    bool IsQuestActive(const CCharString& quest_name) const; // 0x004AF610
#ifndef FABLE_RETAIL_CQUESTMANAGER_COMPLETIONUI
    long GetIndexFromRegisteredQuest(const CCharString& name) const;   // 0x004AF740
#endif
private:
#ifdef FABLE_RETAIL_QUEST_MANAGER_DEACTIVATE
    void DeactivateQuest(CCountedPointer<CActiveQuest> quest, unsigned long reason);
public:
    void ClearQuestPersistScript(const CCharString& name);
    void RemoveActiveQuestCardAndMakeAvailableAgain(const CCharString& name,bool available);
private:
#endif
    void ActivateQuests(const CArray<CActivateQuestInfo>& quests);   // 0x004B3CE0
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTS
    // (wf4, row 0x004B3CE0) Ego_r.pdb / FableWin.pdb ?AllocateQuestID@CQuestManager@@AAEJXZ (private; out of line in Ego_r at
    // 0x004B4670, expanded in retail ActivateQuests at 0x004B3EFA and 0x004B4063: `mov eax,[this+84h] ; <id> ; inc eax ;
    // mov [this+84h],eax`).
    long AllocateQuestID() { return CurrentQuestID++; }
#endif
    CScriptDataBase* GetMasterScriptDataForScript(const CScriptInfo& script_info);   // 0x004AFA10
    void LoadMasterScriptDataFromGameState(CScriptDataBase& script_data, const CCharString& quest_name);   // 0x004B3760
    void LoadResourcesForQuests(const CArray<CCharString>& quest_names);   // 0x004B2510
public:
#endif
    // Ego_r.pdb / FableWin.pdb ?LoadGameState@CQuestManager@@QAEXAAVCStringParser@@@Z (retail 0x004B5500).
    void LoadGameState(CStringParser& parser);
#ifdef FABLE_RETAIL_CQUESTMANAGER_CLEARQUESTPERSISTSCRIPT
    // (NF85, row 0x004B39B0) Ego_r.pdb / FableWin.pdb ?ClearQuestPersistScript@CQuestManager@@QAEXABVCCharString@@@Z (Ego_d.pdb: this,
    // quest_name): the runtime persistence entry dropped, then the thing manager's persistence data for that section.
    void ClearQuestPersistScript(const CCharString& quest_name);
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
    // (chunk Q25) Ego_r.pdb / FableWin.pdb ?SaveGameState@CQuestManager@@QAEXAAVCCharString@@@Z (retail 0x004B5EE0) and the private
    // ?SaveMasterScriptDataToGameState@CQuestManager@@AAEXAAVCScriptDataBase@@ABVCCharString@@@Z (retail 0x004B5030).
    void SaveGameState(CCharString& text);
private:
    void SaveMasterScriptDataToGameState(CScriptDataBase& data, const CCharString& quest_name);   // 0x004B5030
#endif
private:
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    CCountedPointer<class CGameScriptThingManager> PGameScriptThingManager;
#else
    unsigned char _pad_0x04[0x0c - 0x04];
#endif                    // +0x04 PGameScriptThingManager (CCountedPointer)
    NQuestManager::CRuntimeQuestPersistence RuntimeQuestPersistence;   // +0x0c (0x20 bytes)
#ifdef FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
    // (chunk Q25, needs FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST) the two members typed, Ego_r.pdb types at the retail offsets.
    std::vector<CCharString> RegisteredQuestNames;           // +0x2c
    std::list<CCountedPointer<CActiveQuest> > ActiveQuests;  // +0x38
#else
    unsigned char _pad_0x2c[0x3c - 0x2c];                    // +0x2c RegisteredQuestNames, ActiveQuests
#endif
    std::list<std::pair<CCharString, unsigned long> > PendingQuestsToDeactivate;   // +0x3c
    std::vector<CCharString> CreatureGenerationDisabledQuests;   // +0x40
    std::vector<CCharString> BetweenStartAndEndScreenQuests; // +0x4c (Ego_r vector<CCharString>)
    std::list<CQuestCard> AvailableQuestCardTypes;           // +0x58
#elif defined(FABLE_RETAIL_CQUESTMANAGER_POSTBOAST)
private:
    // Full original owner retained. Unused composite objects stay opaque at their native sizes.
    CCountedPointer<class CGameScriptThingManager> PGameScriptThingManager;
    unsigned char RuntimeQuestPersistence[0x20]; // NQuestManager::CRuntimeQuestPersistence
    std::vector<CCharString> RegisteredQuestNames;
    std::list<CCountedPointer<CActiveQuest> > ActiveQuests;
    std::list<std::pair<CCharString,unsigned long> > PendingQuestsToDeactivate;
    std::vector<CCharString> CreatureGenerationDisabledQuests;
    std::vector<CCharString> BetweenStartAndEndScreenQuests;
#ifdef FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
    std::list<CQuestCard> AvailableQuestCardTypes;
#else
    unsigned char AvailableQuestCardTypes[4]; // std::list<CQuestCard>
#endif
#elif defined(FABLE_RETAIL_CQUESTMANAGER_BOASTUI)
private:
    unsigned char _pad_0x04[0x2c - 0x04];                    // +0x04 PGameScriptThingManager, RuntimeQuestPersistence
    std::vector<CCharString> RegisteredQuestNames;           // +0x2c (Ego_r vector<CCharString>)
    std::list<CCountedPointer<CActiveQuest> > ActiveQuests;  // +0x38 (Ego_r list<CCountedPointer<CQuestManager::CActiveQuest> >)
    unsigned char _pad_0x3c[0x5c - 0x3c];                    // +0x3c PendingQuestsToDeactivate .. AvailableQuestCardTypes
#elif defined(FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK)
private:
    unsigned char _pad_0x04[0x4c - 0x04];                    // +0x04 PGameScriptThingManager .. ActiveQuestsStack
    std::vector<CCharString> BetweenStartAndEndScreenQuests; // +0x4c (Ego_r vector<CCharString>)
    unsigned char _pad_0x58[0x5c - 0x58];                    // +0x58 AvailableQuestCardTypes
#else
#ifdef FABLE_RETAIL_CQUESTMANAGER_GAMESCRIPTTHINGMANAGER   // opt-in (account C, 2026-12-26, row 0x008D1B80): ?GetGameScriptThingManager@CQuestManager@@QAEAAVCGameScriptThingManager@@XZ (FableWin.pdb), inline in Fable.exe, over the first member with its type of Ego_r.pdb
    class CGameScriptThingManager& GetGameScriptThingManager() { return *PGameScriptThingManager; }
private:
    CCountedPointer<class CGameScriptThingManager> PGameScriptThingManager;   // +0x04
    unsigned char _pad_0x0c[0x5c - 0x0c];                    // +0x0c RuntimeQuestPersistence .. AvailableQuestCardTypes
#else
private:
    unsigned char _pad_0x04[0x5c - 0x04];                    // +0x04 PGameScriptThingManager .. AvailableQuestCardTypes
#endif
#endif
    std::list<CIntelligentPointer<CThing> > ActiveQuestCards;    // +0x5c
    std::list<CIntelligentPointer<CThing> > CompletedQuestCards; // +0x60
    unsigned long FrameBoastsLastUpdated;                    // +0x64
    std::list<CBoast> Boasts;                                // +0x68 (Ego_r list<CQuestManager::CBoast>)
    std::list<CBoast> AcceptedBoasts;                        // +0x6c
    std::list<CBoast> TempBoasts;                            // +0x70
#ifdef FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    class CObjective;
    std::list<CObjective> Objectives;
#else
    unsigned char _pad_0x74[0x78 - 0x74];
#endif                    // +0x74 Objectives
    CScriptInfoManager* ScriptInfoManager;                   // +0x78 (ActivateMultipleQuests 0x004B42E4 `mov ecx,[edi+78h]`)
#else
    unsigned char _pad_0x74[0x7c - 0x74];                    // +0x74 Objectives, ScriptInfoManager
#endif
    CWorld* World;                                           // +0x7c (LoadGameState: `mov ecx,[ebx+7Ch]`, virtual slot 3 GetThingManager)
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
    unsigned char _pad_0x80[0x84 - 0x80];                    // +0x80 GameInterface
    long CurrentQuestID;                                     // +0x84 (ActivateQuests 0x004B3EFA `mov eax,[ebp+84h] ; inc eax`)
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTS
    // Nested opt-in (wf4, row 0x004B3CE0 ActivateQuests, for the same-TU body of LoadResourcesForQuests 0x004B2510): Ego_r.pdb
    // DayActive +0x8c / NightActive +0x8d (LoadResourcesForQuests 0x004B2510 reads both; the default branch below names them too).
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    CActiveQuest* PQuestCurrentlyRunning;
#else
    unsigned char _pad_0x88[0x8c - 0x88];
#endif                    // +0x88 PQuestCurrentlyRunning
    bool DayActive;                                          // +0x8c
    bool NightActive;                                        // +0x8d
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    bool WorldDestructed;
#else
    unsigned char _pad_0x8e[0x8f - 0x8e];
#endif                    // +0x8e WorldDestructed
#else
    unsigned char _pad_0x88[0x8f - 0x88];                    // +0x88 PQuestCurrentlyRunning .. WorldDestructed
#endif
#else
    unsigned char _pad_0x80[0x8f - 0x80];                    // +0x80 GameInterface .. WorldDestructed
#endif
    bool QuestCardsNeedUpdating;                             // +0x8f (LoadGameState 0x004B556C `mov byte ptr [ebx+8Fh],0`)
    unsigned char _pad_0x90[0x98 - 0x90];                    // +0x90 HeroMapNumber, LastAutoSaveFrame
    long NumberOfQuestsBetweenStartAndFinishScreens;         // +0x98 (LoadGameState 0x004B5ECD)
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
    std::set<CCharString> QuestsWithResourcesLoadedThatAreNotActivated;   // +0x9c (Ego_r set<CCharString>; ActivateQuests `lea ecx,[ebp+9Ch]`)
#ifdef FABLE_RETAIL_QUEST_MANAGER_LIFECYCLE
    CIntelligentPointer<CThing> PMostRecentValidUsedTarget;
    CCharString PMostRecentValidUsedTargetName;
#else
    unsigned char _pad_0xa8[0xb4 - 0xa8];
#endif                    // +0xa8 PMostRecentValidUsedTarget, PMostRecentValidUsedTargetName
#else
    unsigned char _pad_0x9c[0xb4 - 0x9c];                    // +0x9c QuestsWithResourcesLoadedThatAreNotActivated .. PMostRecentValidUsedTargetName
#endif
#else
#ifdef FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#ifdef FABLE_RETAIL_CARD_ACTIVATION_PASS33
public:
    class CObjective;
private:
    std::list<CObjective> Objectives;
    class CScriptInfoManager* ScriptInfoManager;
public:
    bool ActivateFeat(long);
    bool IsActiveQuestBetweenQuestStartAndFinishScreensInRegion(const CCharString&) const;
    bool ActivateQuest(const CCharString&, bool, bool);
private:
#else
    unsigned char _pad_0x74[8];
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
    // Original PDB reference, native receiver+0x7c; same storage as the old pointer branch.
    class CWorld& World;
#else
    class CWorld* World;
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
    unsigned char _pad_0x80[8];
    CActiveQuest* PQuestCurrentlyRunning;
#ifdef FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
    bool DayActive,NightActive,WorldDestructed,QuestCardsNeedUpdating;
    unsigned char _pad_0x90[0xb4-0x90];
#else
    unsigned char _pad_0x8c[0xb4-0x8c];
#endif
#else
    unsigned char _pad_0x80[0xb4-0x80];
#endif
#else
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
    unsigned char _pad_0x74[0x88-0x74];
    CActiveQuest* PQuestCurrentlyRunning;
    unsigned char _pad_0x8c[0xb4-0x8c];
#else
#ifdef FABLE_RETAIL_CQUESTMANAGER_SETMOSTRECENTVALIDUSEDTARGET
    unsigned char _pad_0x74[0xa8 - 0x74];                    // +0x74 Objectives .. QuestsWithResourcesLoadedThatAreNotActivated
    CIntelligentPointer<CThing> PMostRecentValidUsedTarget;  // +0xa8
    unsigned char _pad_0xb0[0xb4 - 0xb0];                    // +0xb0 PMostRecentValidUsedTargetName
#else
    unsigned char _pad_0x74[0xb4 - 0x74];                    // +0x74 Objectives .. PMostRecentValidUsedTargetName
#endif
#endif
#endif
#endif
public:
#ifdef FABLE_RETAIL_CQUESTMANAGER_ONACTIVATEENTITY
    // Retail opt-in (chunk 846, row 0x0051FD80 CThingManager::LoadSingleThing): Ego_r.pdb / FableWin.pdb
    // ?OnActivateEntity@CQuestManager@@QAEXAAVCThing@@@Z, out of line at 0x004AFA60 (`mov ecx,[013B89FCh] ; push ebp ; call`; the
    // catalog row's name). Declaration only: no layout change.
    void OnActivateEntity(CThing&);                                      // 0x004AFA60
#endif
    static void CheckRetailLayout() {
        FABLE_STATIC_ASSERT_AT(513, offsetof(CQuestManager, ActiveQuestCards) == 0x5c);
#ifdef FABLE_RETAIL_CQUESTMANAGER_REGIONLOCK
        FABLE_STATIC_ASSERT_AT(515, offsetof(CQuestManager, BetweenStartAndEndScreenQuests) == 0x4c);
#endif
        FABLE_STATIC_ASSERT_AT(517, offsetof(CQuestManager, AcceptedBoasts) == 0x6c);
        FABLE_STATIC_ASSERT_AT(518, offsetof(CQuestManager, TempBoasts) == 0x70);
        FABLE_STATIC_ASSERT_AT(519, sizeof(CBoast) == 0x20);
    }
#ifdef FABLE_RETAIL_CQUESTMANAGER_FINISHSCREEN
    // Ego_r.pdb / FableWin.pdb ?OnQuestFinishScreenDisplayed@CQuestManager@@QAE_NABVCCharString@@@Z (retail 0x004B0160).
public:
    bool OnQuestFinishScreenDisplayed(const CCharString& questName);     // 0x004B0160
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ISQUESTFAILED
    // LF1 opt-in (link-first, row 0x004AF280): Ego_r.pdb 0x004B4600 + FableWin.pdb 0x01C53A50 ?IsQuestFailed@CQuestManager@@QBE_NABVCCharString@@@Z,
    // out of line in retail at 0x004AF280 (`xor al,al ; ret 4`); called by CGameScriptInterface::IsQuestFailed 0x00892F70. Declaration
    // only, no layout change. Last in the class, so the access specifier reaches nothing after the block.
public:
    bool IsQuestFailed(const CCharString& quest_name) const;             // 0x004AF280
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE_ONE
public:
    void AddAvailableQuestCardType(CCharString const&, CCharString const&, bool);
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDFEATCARD_ONE
public:
    void AddFeatCard(long, CCharString const&, CCharString const&);
#endif
};
FABLE_STATIC_ASSERT_AT(527, sizeof(CQuestManager) == 0xb4);
#ifdef FABLE_RETAIL_CARD_ACTIVATION_PASS33
class CIsQuestCardWithFeatIndex : public std::unary_function<CQuestManager::CQuestCard,bool> {
public:
    explicit CIsQuestCardWithFeatIndex(long index) : FeatIndex(index) {}
    bool operator()(const CQuestManager::CQuestCard&) const;
private:
    long FeatIndex;
};
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTINFO_RANGE_CALLS
// Per-TU opt-in (off by default; needs FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS and FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29):
// Inline-budget: noinline on both range helpers -- without it the copy of 0x004BB2E0 in the rows 0x004B4A10 and 0x004B5500 expands them.
// vector<CActivateQuestInfo>::_M_insert_overflow 0x004BB2E0 calls the two range helpers 0x004B8190 and 0x004B81D0, while the same unit's
// vector<CCharString> expands its own. The specializations have the text of the general form in stlport/fable_containers.h, out of line.
namespace std {
#ifdef _MSC_VER
template<> inline __declspec(noinline)
#else
template<> inline
#endif
CQuestManager::CActivateQuestInfo* FABLE_FASTCALL __uninitialized_copy(CQuestManager::CActivateQuestInfo* first,CQuestManager::CActivateQuestInfo* last,CQuestManager::CActivateQuestInfo* result,const __false_type&) {   // 0x004B8190
    CQuestManager::CActivateQuestInfo* cur=result;for(;first!=last;++first,++cur) _Construct(&*cur,*first);return cur;
}
#ifdef _MSC_VER
template<> inline __declspec(noinline)
#else
template<> inline
#endif
CQuestManager::CActivateQuestInfo* FABLE_FASTCALL __uninitialized_fill_n(CQuestManager::CActivateQuestInfo* first,unsigned int n,const CQuestManager::CActivateQuestInfo& x,const __false_type&) {   // 0x004B81D0
    CQuestManager::CActivateQuestInfo* cur=first;for(;n>0;--n,++cur) _Construct(&*cur,x);return cur;
}
}
#endif
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CQuestManager = 0x114.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CQuestManager = 0xb4.
// Retail evidence: 3 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

struct CActiveQuest;
class CCPPointerInfo;
class CCharStringData;
class CGameScriptInterface;
class CGameScriptThingManager;
class CScriptInfoManager;
class CWorld;

#pragma pack(push, 1)
class CQuestManager {
public:
    void*                    __vftable;                      // +0x00 vptr, or first dword of a flattened base subobject
    CGameScriptThingManager* PGameScriptThingManager_Data;   // +0x04 CCountedPointer<CGameScriptThingManager>::Data
    CCPPointerInfo*          PGameScriptThingManager_Info;   // +0x08 CCountedPointer<CGameScriptThingManager>::Info
    unsigned char            RuntimeQuestPersistence[0x20];  // +0x0c CRuntimeQuestPersistence
    unsigned char            RegisteredQuestNames[0xc];      // +0x2c vector<CCharString,std::allocator<CCharString>_>
    unsigned char            ActiveQuests[0x4];              // +0x38 list<CCountedPointer<CQuestManager::CActiveQuest>,std::allocator<CCountedPointer<CQuestManager::CActiveQuest>_>_>
    unsigned char            PendingQuestsToDeactivate[0x4]; // +0x3c list<std::pair<CCharString,unsigned_long>,std::allocator<std::pair<CCharString,unsigned_long>_>_>
    unsigned char            CreatureGenerationDisabledQuests[0xc];  // +0x40 vector<CCharString,std::allocator<CCharString>_>
    unsigned char            BetweenStartAndEndScreenQuests[0xc];  // +0x4c vector<CCharString,std::allocator<CCharString>_>
    unsigned char            AvailableQuestCardTypes[0x4];   // +0x58 list<CQuestManager::CQuestCard,std::allocator<CQuestManager::CQuestCard>_>
    unsigned char            ActiveQuestCards[0x4];          // +0x5c list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned char            CompletedQuestCards[0x4];       // +0x60 list<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    unsigned long            FrameBoastsLastUpdated;         // +0x64
    unsigned char            Boasts[0x4];                    // +0x68 list<CQuestManager::CBoast,std::allocator<CQuestManager::CBoast>_>
    unsigned char            AcceptedBoasts[0x4];            // +0x6c list<CQuestManager::CBoast,std::allocator<CQuestManager::CBoast>_>
    unsigned char            TempBoasts[0x4];                // +0x70 list<CQuestManager::CBoast,std::allocator<CQuestManager::CBoast>_>
    unsigned char            Objectives[0x4];                // +0x74 list<CQuestManager::CObjective,std::allocator<CQuestManager::CObjective>_>
    CScriptInfoManager*      ScriptInfoManager;              // +0x78
    CWorld*                  World;                          // +0x7c
    CGameScriptInterface*    GameInterface;                  // +0x80
    long                     CurrentQuestID;                 // +0x84
    CActiveQuest*            PQuestCurrentlyRunning;         // +0x88
    bool                     DayActive;                      // +0x8c
    bool                     NightActive;                    // +0x8d
    bool                     WorldDestructed;                // +0x8e
    bool                     QuestCardsNeedUpdating;         // +0x8f
    long                     HeroMapNumber;                  // +0x90
    long                     LastAutoSaveFrame;              // +0x94
    long                     NumberOfQuestsBetweenStartAndFinishScreens; // +0x98
    unsigned char            QuestsWithResourcesLoadedThatAreNotActivated[0xc];  // +0x9c set<CCharString,std::less<CCharString>,std::allocator<CCharString>_>
    unsigned char            PMostRecentValidUsedTarget[0x8]; // +0xa8 CIntelligentPointer<CThing>
    CCharStringData*         PMostRecentValidUsedTargetName_PStringData; // +0xb0 CCharString::PStringData
#ifdef FABLE_RETAIL_CQUESTMANAGER_REMOVEALLAVAILABLEQUESTCARDS
    // Opt-in (E1_CALLS_2, rows 0x004AFDB0 / 0x00891510): declarations only, no layout change. Ego_r.pdb 0x004B6380 (20 bytes) + FableWin.pdb
    // ?RemoveAllAvailableQuestCards@CQuestManager@@QAEXXZ.
    class CQuestCard;
    void RemoveAllAvailableQuestCards();                     // 0x004AFDB0
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE_ONE
public:
    void AddAvailableQuestCardType(CCharString const&, CCharString const&, bool);
#endif
#ifdef FABLE_RETAIL_CQUESTMANAGER_ADDFEATCARD_ONE
public:
    void AddFeatCard(long, CCharString const&, CCharString const&);
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(584, sizeof(CQuestManager) == 0xb4);
FABLE_STATIC_ASSERT_AT(585, offsetof(CQuestManager, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(586, offsetof(CQuestManager, PGameScriptThingManager_Data) == 0x4);
FABLE_STATIC_ASSERT_AT(587, offsetof(CQuestManager, PGameScriptThingManager_Info) == 0x8);
FABLE_STATIC_ASSERT_AT(588, offsetof(CQuestManager, RuntimeQuestPersistence) == 0xc);
FABLE_STATIC_ASSERT_AT(589, offsetof(CQuestManager, RegisteredQuestNames) == 0x2c);
FABLE_STATIC_ASSERT_AT(590, offsetof(CQuestManager, ActiveQuests) == 0x38);
FABLE_STATIC_ASSERT_AT(591, offsetof(CQuestManager, PendingQuestsToDeactivate) == 0x3c);
FABLE_STATIC_ASSERT_AT(592, offsetof(CQuestManager, CreatureGenerationDisabledQuests) == 0x40);
FABLE_STATIC_ASSERT_AT(593, offsetof(CQuestManager, BetweenStartAndEndScreenQuests) == 0x4c);
FABLE_STATIC_ASSERT_AT(594, offsetof(CQuestManager, AvailableQuestCardTypes) == 0x58);
FABLE_STATIC_ASSERT_AT(595, offsetof(CQuestManager, ActiveQuestCards) == 0x5c);
FABLE_STATIC_ASSERT_AT(596, offsetof(CQuestManager, CompletedQuestCards) == 0x60);
FABLE_STATIC_ASSERT_AT(597, offsetof(CQuestManager, FrameBoastsLastUpdated) == 0x64);
FABLE_STATIC_ASSERT_AT(598, offsetof(CQuestManager, Boasts) == 0x68);
FABLE_STATIC_ASSERT_AT(599, offsetof(CQuestManager, AcceptedBoasts) == 0x6c);
FABLE_STATIC_ASSERT_AT(600, offsetof(CQuestManager, TempBoasts) == 0x70);
FABLE_STATIC_ASSERT_AT(601, offsetof(CQuestManager, Objectives) == 0x74);
FABLE_STATIC_ASSERT_AT(602, offsetof(CQuestManager, ScriptInfoManager) == 0x78);
FABLE_STATIC_ASSERT_AT(603, offsetof(CQuestManager, World) == 0x7c);
FABLE_STATIC_ASSERT_AT(604, offsetof(CQuestManager, GameInterface) == 0x80);
FABLE_STATIC_ASSERT_AT(605, offsetof(CQuestManager, CurrentQuestID) == 0x84);
FABLE_STATIC_ASSERT_AT(606, offsetof(CQuestManager, PQuestCurrentlyRunning) == 0x88);
FABLE_STATIC_ASSERT_AT(607, offsetof(CQuestManager, DayActive) == 0x8c);
FABLE_STATIC_ASSERT_AT(608, offsetof(CQuestManager, NightActive) == 0x8d);
FABLE_STATIC_ASSERT_AT(609, offsetof(CQuestManager, WorldDestructed) == 0x8e);
FABLE_STATIC_ASSERT_AT(610, offsetof(CQuestManager, QuestCardsNeedUpdating) == 0x8f);
FABLE_STATIC_ASSERT_AT(611, offsetof(CQuestManager, HeroMapNumber) == 0x90);
FABLE_STATIC_ASSERT_AT(612, offsetof(CQuestManager, LastAutoSaveFrame) == 0x94);
FABLE_STATIC_ASSERT_AT(613, offsetof(CQuestManager, NumberOfQuestsBetweenStartAndFinishScreens) == 0x98);
FABLE_STATIC_ASSERT_AT(614, offsetof(CQuestManager, QuestsWithResourcesLoadedThatAreNotActivated) == 0x9c);
FABLE_STATIC_ASSERT_AT(615, offsetof(CQuestManager, PMostRecentValidUsedTarget) == 0xa8);
FABLE_STATIC_ASSERT_AT(616, offsetof(CQuestManager, PMostRecentValidUsedTargetName_PStringData) == 0xb0);

#endif // FABLE_RETAIL_CQUESTMANAGER
#endif // FABLE_ENGINE_CQUESTMANAGER_H
