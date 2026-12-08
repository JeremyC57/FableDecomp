// NScript::CV_SingingStonesScript::WatchForCompleteTune() -- each time four stones have been struck, compare the hero's tune with the
// winning play list and the rude one: the winning tune (DBAC) has the speak marker say so, puts the stones in sync and, once the demon door
// has taken the sync, kills the stone effects and deactivates both singing-stones quests; the rude tune (CDBA), the first time, plays the
// CAM_Stones movie with its line and spawns a balverine at every M_StonesSpawnEnemy marker against the hero; any other tune plays the movie
// with the speak marker singing the tune back ("TEXT_QST_060_NAME_" + one letter per stone). Both movies clear the stone effects.
// Leaf: ?WatchForCompleteTune@CV_SingingStonesScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED2BB0, 1984 bytes, plain `ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForCompleteTune@CV_SingingStonesScript@NScript@@QAEXXZ; bound at 0x00ED2BB0 (witness Main
//   0x00ED10A0, which spawns the thread).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 / operator+=(const char*) 0x0099F100,
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, CBaseObject() 0x0099A380 / ~CBaseObject 0x0099A430, ~CScriptThing 0x004AA840,
//   ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, ~vector<CScriptThing> 0x008AC970, vector<CScriptThing>::erase(first,
//   last) 0x008AC9D0, KillAllThingsInVector 0x00CBED82, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; through the interface (+0x40)
//   NewScriptFrame (7), GetHero (70), GetAllThingsWithScriptName (75), GetNearestWithScriptName (77), CreateCreature (91),
//   DeactivateQuestLater (281), AddNewConversation (364), AddPersonToConversation (365), AddLineToConversation (366), StartMovieSequence
//   (370), Pause (376), PauseAllNonScriptedEntities (379), CameraUseCameraPoint (412), CameraDefault (416), GiveThingBestEnemyTarget (451);
//   the spawn markers' GetPos (CScriptThing slot 6).
// Layout: CurrentPlayListIndex +0x48, PlayList +0x4C, RudePlayList +0x5C, YourPersonalPlayList +0x6C, EffectList +0x7C
//   (engine/CV_SingingStonesScript.h); CQ_SunnyvaleMasterData::SingingStonesInSync +0x140 (engine/CQ_SunnyvaleMasterData.h).
// Shape: the generated-script form (TRetVoid _Fail_Val, `return _Fail_Val.Return();`), the movie block of the landed cut-scene rows
//   (movie object, StartMovieSequence, then the cached interface pointer round PauseAllNonScriptedEntities, as the landed 0x00D6D670 /
//   0x00DC0FF0: CWideScreenMagicPauseEntities keeps the pointer on the stack, retail has it in ebp), the movie body in an inner scope so the
//   speaker / spawn list die before PauseAllNonScriptedEntities(false) as in retail. Winner block last in the layout, as VC7.1 places it.
// Inline-budget: retail calls ~CScriptThing 0x004AA840 out of line at the rude block's two scope ends (balverine, speaker + spawn list)
//   and at every winner exit, and expands it only at the other movie block's scope end. `#pragma inline_depth(0)` round those two scope
//   ends and round the winner's wait loop (the landed 0x00D73F40 / 0x00D33280 / 0x00D32630 device) reproduces that split and with it the
//   retail stack packing (without: 2056 / 2016 / 2080 v 1984; T1B7 b1 probes/RESULTS.tsv). Scaffolding, DEBT.
// Pick-any (EXTRA_RULES 2026-11-21 / 2026-11-24): one emitted copy differs from retail, not referenced by the leaf, bound at HEAD and
//   object-identical (bytes, relocation symbols, COMDAT select-any) to the landed HEAD copies:
//   ??1CScriptGameResourceObjectMovieBase@@UAE@XZ (25 v 66 at 0x006E7B80; symeq 7e8ec4a9cd4b = 0x00D321C0 / 0x00D32630 / 0x00D62480 /
//   0x00D6D670 / 0x00D8BCD0; T3 nf340). The copy-EQ texts move this leaf (v 1984): declared-only ~CCountedPointer<MovieBase> dropped 2072,
//   FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR 1932, NF343's M (inline body at row end) 2072. Debt, booked.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_WATCHFORCOMPLETETUNE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE          // retail calls ~vector<CScriptThing> 0x008AC970
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // retail calls vector<CScriptThing>::erase(first, last) 0x008AC9D0
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_SingingStonesScript.h"
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();   // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/TRetVoid.h"
inline CScriptThing::~CScriptThing() { }
void FABLE_FASTCALL KillAllThingsInVector(CGameScriptInterfaceBase& game, const std::vector<CScriptThing>& things, bool b);   // 0x00CBED82

void NScript::CV_SingingStonesScript::WatchForCompleteTune()
{
    TRetVoid _Fail_Val;
    bool RudeTunePlayed = false;
    for (; !false; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (CurrentPlayListIndex == 4) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            bool winner = true;
            bool rude = true;
            for (long i = 0; i < 4; ++i) {
                if (PlayList[i] != YourPersonalPlayList[i]) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    winner = false;
                }
                if (RudePlayList[i] != YourPersonalPlayList[i]) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    rude = false;
                }
            }
            if (winner) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptThing speaker = Game->GetNearestWithScriptName(Game->GetHero(), "SpeakMarker");
                long conversation = Game->AddNewConversation(speaker, true, true);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_DBAC", false, speaker, Game->GetHero());
                MasterScriptData->SingingStonesInSync = true;
                CurrentPlayListIndex = 0;
#pragma inline_depth(0)
                while (MasterScriptData->SingingStonesInSync) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#pragma inline_depth()
                KillAllThingsInVector(*Game, EffectList, false);
                EffectList.clear();
                Game->DeactivateQuestLater("V_SingingStones", 0);
                Game->DeactivateQuestLater("V_SingingStones_Activate", 0);
                return _Fail_Val.Return();
            } else if (rude && !RudeTunePlayed) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RudeTunePlayed = true;
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                {
                Game->Pause(1.0f);
                Game->CameraUseCameraPoint("CAM_Stones", 0, 0, -1.0f, 0, -1);
                CScriptThing speaker = Game->GetNearestWithScriptName(Game->GetHero(), "SpeakMarker");
                long conversation = Game->AddNewConversation(speaker, true, true);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_CDBA", false, speaker, Game->GetHero());
                CurrentPlayListIndex = 0;
                std::vector<CScriptThing> spawn_points;
                Game->GetAllThingsWithScriptName("M_StonesSpawnEnemy", spawn_points);
                for (unsigned long i = 0; i < spawn_points.size(); ++i) {
                    CScriptThing balverine = Game->CreateCreature("CREATURE_BALVERINE_01", spawn_points[i].GetPos(), "", false);
                    Game->GiveThingBestEnemyTarget(balverine, Game->GetHero());
#pragma inline_depth(0)
                }
#pragma inline_depth()
                Game->Pause(2.0f);
                Game->CameraDefault();
                KillAllThingsInVector(*Game, EffectList, false);
                EffectList.clear();
#pragma inline_depth(0)
                }
#pragma inline_depth()
                game->PauseAllNonScriptedEntities(false);
            } else {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CCharString text("TEXT_QST_060_NAME_");
                for (long i = 0; i < 4; ++i) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    switch (YourPersonalPlayList[i]) {
                    case 0: text += "A"; break;
                    case 1: text += "B"; break;
                    case 2: text += "C"; break;
                    case 3: text += "D"; break;
                    }
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase movie;
                Game->StartMovieSequence("", movie);
                CGameScriptInterfaceBase* game = Game;
                game->PauseAllNonScriptedEntities(true);
                {
                Game->Pause(1.0f);
                Game->CameraUseCameraPoint("CAM_Stones", 0, 0, -1.0f, 0, -1);
                CurrentPlayListIndex = 0;
                CScriptThing speaker = Game->GetNearestWithScriptName(Game->GetHero(), "SpeakMarker");
                long conversation = Game->AddNewConversation(speaker, true, true);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                Game->AddLineToConversation(conversation, text, false, speaker, Game->GetHero());
                Game->Pause(2.0f);
                Game->CameraDefault();
                KillAllThingsInVector(*Game, EffectList, false);
                EffectList.clear();
                }
                game->PauseAllNonScriptedEntities(false);
            }
        }
    }
}