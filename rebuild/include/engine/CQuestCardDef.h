#ifndef FABLE_ENGINE_CQUESTCARDDEF_H
#define FABLE_ENGINE_CQUESTCARDDEF_H
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
// Both original PDB enum records: int, sole enumerator zero.
enum EQuestCardPrerequisite { QUEST_PREREQUISITE_RENOWN = 0 };
// Layout: both original complete PDB classes, native005e5118/005e5e63;
// original vector contracts20 to12; native RewardObjects+4c,QuestEpilogue+70.
class CQuestCardDef:public CSubDefClassBase {
public:
 long QuestName,QuestSummary,QuestObjective,SuccessSummary;
 CDefString RegionName,TeleporterRegionName;
 long InventoryCategory,RenownReward,GoldReward;
 std::vector<long> RewardObjects;
 bool IsCore,IsVignette,IsExclusive,MakeVignetteRouteAppearOnMinimap;
 std::map<EQuestCardPrerequisite,long> Prerequisites;
 long NumBoasts;
 bool CanPlayerCancel;
 unsigned long QuestEpilogue;
#ifdef FABLE_RETAIL_CQUESTCARDDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E2333 CQuestCardDef::Alloc): the static allocator ?Alloc@CQuestCardDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CQUESTCARDDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004E2333 CQuestCardDef::Alloc): declarations only, no layout change.
    // ??0CQuestCardDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E00BC; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CQuestCardDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CQuestCardDef@@UAEXAAVCPersistContext@@@Z 0x004E795A (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CQuestCardDef@@UAEXPBVCDefClassBase@@@Z 0x004E4294 (Ego_r.pdb + FableWin.pdb)
    //   ?GetSizeofClass@CQuestCardDef@@UAEKXZ 0x004E00E9 (FableWin.pdb name set only: one PDB)
public:
    CQuestCardDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CQuestCardDef)==0x74);
FABLE_STATIC_ASSERT_AT(24, offsetof(CQuestCardDef,RewardObjects)==0x4c);
FABLE_STATIC_ASSERT_AT(25, offsetof(CQuestCardDef,QuestEpilogue)==0x70);
#endif
