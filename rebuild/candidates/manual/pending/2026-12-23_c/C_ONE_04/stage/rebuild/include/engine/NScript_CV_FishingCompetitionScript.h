#ifndef FABLE_NSCRIPT_CV_FISHINGCOMPETITIONSCRIPT_H
#define FABLE_NSCRIPT_CV_FISHINGCOMPETITIONSCRIPT_H
// Original complete PDB data suffix; retail base/container sizes.
#include "engine/CLevelScriptBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_FishingCompetitionScript:public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_FISHING_SIGN_PASS29
 // Original public members from Ego_r and FableWin; see the retail calls in GenerateSignText.
 void GenerateSignText();
 float GetNextPrizeCategoryWeight();
 CCharString GetHeroTitleTextTag();
#endif
 virtual void Init();
#ifdef FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CBOUNTYHUNTACTIVATIONCHECKER_ONE
 class CBountyHuntActivationChecker;   // opt-in (row 0x00E7FB80): only the name; the row defines the entity script
#endif
 bool BountyHuntActive,OrganiserRanAway,OrganiserKilled,CompetitionRunning,CompetitionWon,RodOfChampsGiven,CommentIRanAway,CompetitorsAttacked,CompetitorsJustGotAttacked;
 long AttackCounter,AttackDayCount,HitCount;bool DoneIntro,RodHintGiven;long PrizeNumber;
 CCharString Winner;float BiggestFish,BiggestCompetitorFish;std::vector<long> SizeComment;
#ifdef FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
 class CFishCompOrganiser;   // agent T1B1 opt-in, defined below
#endif
#ifdef FABLE_RETAIL_FISH_ORGANISER_MAIN
 // Opt-in (MC2, row 0x00E801A0 CFishCompOrganiser::Main): Ego_r.pdb + FableWin.pdb ?SuspendCompetition@CV_FishingCompetitionScript@NScript@@QAEXXZ
 // (landed row 0x00E80C00), the member the organiser spawns as a thread. Declaration only.
 void SuspendCompetition();                                              // 0x00E80C00
#endif
#ifdef FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_ENDCOMPETITION
 // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?EndCompetition@CV_FishingCompetitionScript@NScript@@QAEXXZ. Declaration only.
 void EndCompetition();                                                  // 0x00E7F140
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CV_FishingCompetitionScript)==0x80);
}
#ifdef FABLE_RETAIL_CV_FISHINGCOMPETITIONSCRIPT_CFISHCOMPORGANISER_ALLOC_INCLASS
// Opt-in (agent T1B1, 2026-12-08, row 0x00E7EEF0): the nested entity CFishCompOrganiser. Ego_r.pdb layout (struct_layouts_egor.tsv, 132 bytes):
// CEntityScriptBase 0x14, ParentClass +0x14 (CV_FishingCompetitionScript*), PMasterData +0x18, seh_Hero +0x1c / seh_Organiser +0x2c
// (CScriptGameResourceObjectScriptedThingBase), csargs +0x3c (map<CCharString,CCharString>), CommentHitByHero +0x48, Conversation +0x4c,
// FishingRodsInGame +0x50, FishTypesInGame +0x54, FishingPrizes +0x58, CompetitionEntry +0x5c, RodDef +0x60, FishDef +0x6c (vector<CCharString>);
// retail offsets with STLport's 12-byte map / vectors (the landed ctor row 0x00E7EF70), 0x78 bytes = the Alloc's push 78h. Alloc defined in the
// class (NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script Alloc inline; Ego_r.pdb + FableWin.pdb
// ?Alloc@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z),
// so a row taking its address emits it pick-any. Ctor: the landed row 0x00E7EF70's
// ??0CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z. Virtuals: FableWin.pdb
// ?GetParentScript@..@@UBEPAVCScriptBase@@XZ (public), Ego_r.pdb + FableWin.pdb ?Main / ?OnPredicateFail@..@@EAEXXZ (private).
// Declarations and the in-class Alloc only. Needs engine/CCountedPointer.h, engine/CScriptThing.h and engine/CEntityScriptBase.h first.
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
namespace NScript {
class CV_FishingCompetitionScript::CFishCompOrganiser : public CEntityScriptBase {
public:
 static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_FishingCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CFishCompOrganiser(parent, data, me)); } // 0x00E7EEF0
 CFishCompOrganiser(CV_FishingCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me); // 0x00E7EF70
#ifdef FABLE_RETAIL_FISH_ORGANISER_MAIN
private:
 // Opt-in (MC2, row 0x00E801A0 Main): the private helpers Main calls. Ego_r.pdb + FableWin.pdb ?Initialize@..@@AAEXXZ (0x00E81D10),
 // ?SpeakConversationLine@..@@AAEXVCCharString@@@Z (0x00E80CF0), ?AskForFish@..@@AAEXXZ (0x00E80F10); FableWin.pdb (one PDB)
 // ?AbortActiveConversation@..@@AAEXXZ (0x00E80CD0: RemoveConversation(Conversation, false) when Conversation != -1).
 void Initialize();                                                      // 0x00E81D10
 void AbortActiveConversation();                                         // 0x00E80CD0
 void SpeakConversationLine(CCharString);                                // 0x00E80CF0
 void AskForFish();                                                      // 0x00E80F10
public:
#endif
 virtual CScriptBase* GetParentScript() const;
private:
 virtual void Main();
 virtual void OnPredicateFail();
#ifdef FABLE_RETAIL_FISH_ORGANISER_CUTSCENE_PASS33
 // Ego_r 00ee0bd0 and FableWin 039ebdd0, caller 00e81b40.
 void PlayCutscene(CCharString);
#endif
protected:
 CV_FishingCompetitionScript* ParentClass;                               // +0x14
 CQ_SunnyvaleMasterData* PMasterData;                                    // +0x18
 CScriptGameResourceObjectScriptedThingBase seh_Hero;                    // +0x1c
 CScriptGameResourceObjectScriptedThingBase seh_Organiser;               // +0x2c
 std::map<CCharString,CCharString> csargs;                               // +0x3c
 bool CommentHitByHero;                                                  // +0x48
 long Conversation;                                                      // +0x4c
 long FishingRodsInGame;                                                 // +0x50
 long FishTypesInGame;                                                   // +0x54
 long FishingPrizes;                                                     // +0x58
 CCharString CompetitionEntry;                                           // +0x5c
 std::vector<CCharString> RodDef;                                        // +0x60
 std::vector<CCharString> FishDef;                                       // +0x6c
};
}
FABLE_STATIC_ASSERT_AT(70, sizeof(NScript::CV_FishingCompetitionScript::CFishCompOrganiser) == 0x78);
#endif
#endif
