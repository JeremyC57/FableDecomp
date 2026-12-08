// NScript::CQ_ArenaScript::CrowdChecker() -- the Arena crowd thread. While ArenaCells is loaded: each frame play a random muffled crowd
// loop (heckle / applause / chant) on CellsExitToArena, pause 2..11 s and stop it. While Arena is loaded: show the crowd bar
// (HUD_EXPR_CLAP, 0..400), start one sound per CrowdSoundSource and collect the OBJECT_ARENA_AUDIENCE_01 things; each frame (waiting
// while PauseCrowdChecker is set after a shout) update the bar; every 5 s rank NewCrowdPoints against 0 / 200 / 400 into the happiness
// level, decay the points by 4 (cap 400), restart the source loops from CrowdLoopTags[base][happiness] when the level or
// NewCrowdBaseLevel changed, and animate the on-screen audience (breathe / clap / cheer); when the shout timer runs out and the last shout
// is over, play a SingleShouter shout and start a crowd conversation: a chant of the hero's title or a boo of the round's creatures when
// the crowd is happy, else a cheer; the hero being hit costs 5 points. Leaving Arena removes the bar.
// Leaf: ?CrowdChecker@CQ_ArenaScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F1CCE0, 8068 bytes + three jump tables (0x00F1EBD0 title, 0x00F1EC20 boo, 0x00F1EC40 cheer),
//   thiscall, plain `ret` (one epilogue per return path), no EH frame, frame 0x15C; [esp+0x5C] = the temporary's destruction flag of
//   the PauseCrowdChecker wait loop.
// Identity: Ego_r.pdb + FableWin.pdb ?CrowdChecker@CQ_ArenaScript@NScript@@QAEXXZ (declared in engine/CQ_ArenaScript.h); bound at HEAD
//   (reloc_bindings, caller 0x00F0FB70).
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940, rand 0x00BFEB16, free 0x00BFEA14, operator delete
//   0x00BFE9BC, CBaseClass dtor 0x0099A2E0, ~CScriptThing 0x004AA840 (inline at the cells exits), vector<CScriptThing>::~vector
//   0x008AC970 (inline at the outer exits), vector<unsigned long>::vector(size_type) 0x00A96100, CTimer dtor 0x00CD4470 (inline at the
//   early exits; ctor / operator= / GetTime inline through pDSTGame 0x0143E8F8 slots 87-90); through the interface (+0x40) slots 7, 11,
//   70, 72, 75, 80, 205, 321, 324, 332, 338, 364, 365, 366, 376, 421, 487, 689, 693, 695; CScriptThing slots 6 GetPos, 21 MsgIsHitBy.
// Layout: engine/CQ_ArenaScript.h (retail base): CrowdLoopTags +0x48, ArenaRound +0xA8, NewCrowdPoints +0xF4, NewCrowdHappiness +0xF8,
//   NewCrowdBaseLevel +0xFC, PauseCrowdChecker +0x114; engine/CScriptDef.h ArenaCrowdShoutDelay +0xA64 / ArenaCrowdShoutDelayRandom +0xA68
//   (pGlobalScriptDef 0x0143E90C).
// Shape: generated-script form (terminate checks); the endless loop and the two `for` loops over the thresholds and the audience are in
//   the generated FOR form `if (false) {} else for (...)` (GOTCHAS, T1B8), as is the source-restart loop: with plain `for`s VC7.1 expands
//   ~CTimer at the exits after the threshold loop and in / after the audience loop (7704 v 8068); the endless loop unguarded adds a
//   jump pair at its head (7636). Guard search: endless loop only 7704, + threshold loop 7684, + threshold and audience loops EQ, all four EQ.
//   The case bodies are in title order (retail lays them out NAME_01..NAME_20 through the jump table); the shout delay is
//   `ArenaCrowdShoutDelay + rand() % ArenaCrowdShoutDelayRandom` (retail loads pGlobalScriptDef twice, round the rand call; the other
//   order loads it once, 7688).
// Inferred (DEBT): the four generated FOR guards; `unsigned long sound = 0` before the cells exit thing (retail 0x00F1CDD8 `xor edi,edi`
//   before its ctor call); the happiness / base-level locals start at -1 (retail 0x00F1CD56); MsgIsHitBy("") (retail passes the empty
//   string 0x0122D70E).
// Inline: CScriptThing ctor / dtor and the CTimer ctor / dtor / GetTime defined inline after the include, as the landed 0x00E83D50;
//   CTimer::operator= is FABLE_FORCEINLINE as there (retail expands SetTimer at every assignment; a plain inline calls it once).
//   Inline-budget: CTimer::operator= (SetTimer) at the five assignments.
// Per-TU opt-in (no header change): FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE (retail calls vector<unsigned long>::vector(size_type)).
// Pick-any: pk_all 7 EQ / 0 NEQ, pickany_vs_retail 6 EQ / 0 NEQ.
// Names: local names are descriptive (thresholds, loopTimer, shoutTimer, shoutSound, happiness, baseLevel, soundSources, sound,
//   exitThing, bar, sounds, audience, shouting, shouter, conversation); EHeroTitle enumerators as the landed 0x00E80060.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CQ_ArenaScript.h"
#include "engine/CScriptDef.h"
#include "engine/CDefPointer.h"
#include "engine/CTimer.h"
extern CDefPointer<const CScriptDef> pGlobalScriptDef;     // 0x0143E90C
extern CGameScriptInterfaceBase* pDSTGame;                 // 0x0143E8F8
enum EHeroTitle { TITLE_NONE=0, TITLE_REAPER=1, TITLE_SHADOWHUNTER=2, TITLE_MALEFICUS=3, TITLE_DEATHBRINGER=4, TITLE_ASSASSIN=5, TITLE_NECROMANCER=6, TITLE_AVATAR=7, TITLE_PILGRIM=8, TITLE_LIBERATOR=9, TITLE_PALADIN=10, TITLE_DRUID=11, TITLE_RANGER=12, TITLE_RUNEMASTER=13, TITLE_HOOD=14, TITLE_GLADIATOR=15, TITLE_SABRE=16, TITLE_ARROWDODGER=17, TITLE_PIEMASTER=18, TITLE_CHICKEN_CHASER=19, TITLE_ARSEFACE=20 };
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex, time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
#define TE_T if (IsActiveThreadTerminating()) return
#define CROWD_LINE(tag) Game->AddLineToConversation(conversation, tag, false, shouter, Game->GetHero()); break

void NScript::CQ_ArenaScript::CrowdChecker()
{
    long thresholds[3] = { 0, 200, 400 };
    CTimer loopTimer;
    loopTimer = 0;
    CTimer shoutTimer;
    shoutTimer = 15;
    unsigned long shoutSound = 0;
    long happiness = -1;
    long baseLevel = -1;
    std::vector<CScriptThing> soundSources;
    if (false) {} else for (;; Game->NewScriptFrame()) {
        TE_T;
        while (Game->IsLevelLoaded("ArenaCells")) {
            Game->NewScriptFrame();
            TE_T;
            unsigned long sound = 0;
            CScriptThing exitThing = Game->GetThingWithScriptName("CellsExitToArena");
            while (Game->IsLevelLoaded("ArenaCells")) {
                Game->NewScriptFrame();
                TE_T;
                switch (rand() % 3) {
                case 0:
                    sound = Game->PlayCriteriaSoundOnThing(exitThing, "ARENA_HECKLE_BIG_MUFFLED_LOOP");
                    break;
                case 1:
                    sound = Game->PlayCriteriaSoundOnThing(exitThing, "ARENA_APPLAUSE_MEDIUM_MUFFLED_LOOP");
                    break;
                case 2:
                    sound = Game->PlayCriteriaSoundOnThing(exitThing, "ARENA_CHANT_MUFFLED_LOOP");
                    break;
                }
                Game->Pause(rand() % 10 + 2.0f);
                Game->StopSound(sound);
            }
            TE_T;
        }
        TE_T;
        if (Game->IsLevelLoaded("Arena")) {
            TE_T;
            long bar = Game->AddQuestInfoBar(400.0f, 0.0f, CRGBColour(255, 255, 0, 255), CRGBColour(255, 255, 0, 255), "HUD_EXPR_CLAP", "", 1.0f);
            Game->DisplayQuestInfo(true);
            Game->GetAllThingsWithScriptName("CrowdSoundSource", soundSources);
            std::vector<unsigned long> sounds(soundSources.size());
            std::vector<CScriptThing> audience;
            Game->GetAllThingsWithDefName("OBJECT_ARENA_AUDIENCE_01", audience);
            bool shouting = false;
            while (Game->IsLevelLoaded("Arena")) {
                Game->NewScriptFrame();
                TE_T;
                if (PauseCrowdChecker && shouting) {
                    TE_T;
                    while (PauseCrowdChecker && Game->IsLevelLoaded("Arena")) {
                        Game->NewScriptFrame();
                        TE_T;
                    }
                    TE_T;
                }
                if (Game->IsLevelLoaded("Arena")) {
                    TE_T;
                    Game->UpdateQuestInfoBar(bar, (float)NewCrowdPoints, -1.0f, -1.0f);
                    if (loopTimer.GetTime() <= 0) {
                        TE_T;
                        loopTimer = 5;
                        if (false) {} else for (long i = 2; i >= 0; --i) {
                            TE_T;
                            if (NewCrowdPoints >= thresholds[i] || i == 0) {
                                TE_T;
                                happiness = i;
                                break;
                            }
                        }
                        TE_T;
                        NewCrowdPoints -= 4;
                        if (NewCrowdPoints > 400) {
                            TE_T;
                            NewCrowdPoints = 400;
                        }
                        if (happiness != NewCrowdHappiness || baseLevel != NewCrowdBaseLevel) {
                            TE_T;
                            NewCrowdHappiness = happiness;
                            baseLevel = NewCrowdBaseLevel;
                            if (false) {} else for (unsigned long s = 0; s < soundSources.size(); ++s) {
                                TE_T;
                                Game->StopSound(sounds[s]);
                                Game->Pause(0.2f);
                                sounds[s] = Game->PlayCriteriaSoundOnThing(soundSources[s], CrowdLoopTags[baseLevel][happiness]);
                                shouting = false;
                                Game->Pause(0.3f);
                            }
                            TE_T;
                        }
                        if (false) {} else for (unsigned long a = 0; a < audience.size(); ++a) {
                            TE_T;
                            if (Game->IsCameraPosOnScreen(audience[a].GetPos())) {
                                TE_T;
                                switch (happiness) {
                                case 0:
                                    if (rand() % 2) {
                                        TE_T;
                                        Game->EntityPlayObjectAnimation(audience[a], "IDLE_BREATHE_01", true);
                                    } else {
                                        TE_T;
                                        Game->EntityPlayObjectAnimation(audience[a], "CLAP_LOOP_02", true);
                                    }
                                    break;
                                case 1:
                                    if (rand() % 2) {
                                        TE_T;
                                        Game->EntityPlayObjectAnimation(audience[a], "CHEER_LOOP_01", true);
                                    } else {
                                        TE_T;
                                        Game->EntityPlayObjectAnimation(audience[a], "CLAP_LOOP_02", true);
                                    }
                                    break;
                                case 2:
                                    Game->EntityPlayObjectAnimation(audience[a], "CHEER_LOOP_01", true);
                                    break;
                                }
                            }
                        }
                        TE_T;
                    }
                    if (shoutTimer.GetTime() <= 0) {
                        TE_T;
                        if (!shouting || !Game->IsSoundPlaying(shoutSound)) {
                            TE_T;
                            shouting = true;
                            CScriptThing shouter = Game->GetThingWithScriptName("SingleShouter");
                            shoutSound = Game->PlayCriteriaSoundOnThing(shouter, CrowdLoopTags[baseLevel][happiness]);
                            shoutTimer = pGlobalScriptDef->ArenaCrowdShoutDelay + rand() % pGlobalScriptDef->ArenaCrowdShoutDelayRandom;
                            long conversation = Game->AddNewConversation(shouter, false, false);
                            Game->AddPersonToConversation(conversation, Game->GetHero());
                            if (NewCrowdHappiness > 0) {
                                TE_T;
                                if (rand() % 2) {
                                    TE_T;
                                    switch (Game->GetHeroTitle()) {
                                    case TITLE_ARROWDODGER:     CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_01");
                                    case TITLE_ARSEFACE:        CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_02");
                                    case TITLE_ASSASSIN:        CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_03");
                                    case TITLE_AVATAR:          CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_04");
                                    case TITLE_CHICKEN_CHASER:  CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_05");
                                    case TITLE_DEATHBRINGER:    CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_06");
                                    case TITLE_DRUID:           CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_07");
                                    case TITLE_GLADIATOR:       CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_08");
                                    case TITLE_HOOD:            CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_09");
                                    case TITLE_LIBERATOR:       CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_10");
                                    case TITLE_MALEFICUS:       CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_11");
                                    case TITLE_NECROMANCER:     CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_12");
                                    case TITLE_PALADIN:         CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_13");
                                    case TITLE_PIEMASTER:       CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_14");
                                    case TITLE_PILGRIM:         CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_15");
                                    case TITLE_RANGER:          CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_16");
                                    case TITLE_REAPER:          CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_17");
                                    case TITLE_RUNEMASTER:      CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_18");
                                    case TITLE_SABRE:           CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_19");
                                    case TITLE_SHADOWHUNTER:    CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHANT_NAME_20");
                                    }
                                } else {
                                    TE_T;
                                    switch (ArenaRound) {
                                    case 0: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_WASPS");
                                    case 1: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_HOBBES");
                                    case 2: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_BALVERINES");
                                    case 3: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_UNDEAD");
                                    case 4: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_BANDITS");
                                    case 5: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_EARTH_TROLL");
                                    case 6: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_ROCK_TROLL");
                                    case 7: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_BOO_SCORPION");
                                    }
                                }
                            } else {
                                TE_T;
                                switch (ArenaRound) {
                                case 0: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_WASPS");
                                case 1: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_HOBBES");
                                case 2: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_BALVERINES");
                                case 3: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_UNDEAD");
                                case 4: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_BANDITS");
                                case 5: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_EARTH_TROLL");
                                case 6: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_ROCK_TROLL");
                                case 7: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_SCORPION");
                                case 8: CROWD_LINE("TEXT_QST_005_ARENA_CROWD_CHEER_WASPS");
                                }
                            }
                        }
                    }
                    if (Game->GetHero().MsgIsHitBy("")) {
                        TE_T;
                        NewCrowdPoints -= 5;
                    }
                }
            }
            TE_T;
            Game->RemoveQuestInfoElement(bar);
            Game->DisplayQuestInfo(false);
        }
    }
}