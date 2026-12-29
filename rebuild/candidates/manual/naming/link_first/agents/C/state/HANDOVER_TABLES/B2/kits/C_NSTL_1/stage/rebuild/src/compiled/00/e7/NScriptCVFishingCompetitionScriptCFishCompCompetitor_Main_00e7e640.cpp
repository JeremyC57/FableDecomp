// NScript::CV_FishingCompetitionScript::CFishCompCompetitor::Main() -- a fishing-competition competitor (his ID is his data string): attach to the quest and stay persistent; vanish if the competitors were already attacked; otherwise every frame until they are, flag the attack when the hero hits him (plain hit, or a special ability other than 14), and answer a talk with a paused movie line "TEXT_QST_B15_FISHER<id>" + _SCARED / _INTRO / _FISHCOMMENT_<prize> (once per new prize) / _TIP; finally become scared
// Leaf: ?Main@CFishCompCompetitor@CV_FishingCompetitionScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the one call in DestroyMembers -- ~CCountedPointer<CScriptGameResourceObjectMovieBase> 0x006E7AB0, which
//   Fable.exe calls at these sites. Without the region VC7.1 expands it and Main differs; with that destructor only declared Main is
//   equal, but the copy of ~CScriptGameResourceObjectMovieBase is not that of 0x006E7B80. A plain local movie object gives a wrong Main or a wrong copy too.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7E640, 1604 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CBaseObject ctor 0x0099A380 / dtor 0x0099A430, CBaseClass dtor 0x0099A2E0, scripted-thing handle IsValid
//   0x00CD23B9 / Release 0x00CD2770 / GetScriptThing 0x007E7490 / Speak 0x007E7390 / IsPerformingScriptTask 0x007E7450 /
//   out-of-line dtor 0x007E74D0, movie PImp dtor 0x006E7AB0, IsActiveThreadTerminating 0x00F35B30, GFCharStringToInt 0x0099E7F0,
//   GFIntToCharString 0x0099F830, operator+ 0x0099F690 / 0x0099F600 / 0x0099F570, CCharString 0x0099EBF0 / 0x0099EAE0 / 0x0099E4C0 /
//   operator= 0x0099EFB0, operator delete 0x00BFE9BC; CGameScriptInterface slots 7, 8, 70, 108, 264, 370, 379, 465 EntityAttachToScript,
//   477 SetThingPersistent, 496 EntitySetAsScared, 655 GetActiveQuestName; CScriptThing slots 3, 21, 27, 41, 42.
// Layout: Ego_r.pdb CFishCompCompetitor (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
//   (CV_FishingCompetitionScript, retail = PDB - 0x14: CompetitorsAttacked +0x4f, CompetitorsJustGotAttacked +0x50, AttackCounter
//   +0x54, DoneIntro +0x60, PrizeNumber +0x64, SizeComment (vector<long>) +0x74), PMasterData +0x18.
// Naming wave 35: identity reg 00e7e4af "FishCompCompetitor" in 00e7e370; Alloc 00e7e570; vtable 012ea5a0 slot 1; PDB ?Main@CFishCompCompetitor@CV_FishingCompetitionScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CFishCompCompetitor::Main (wave3/labels_alloc.tsv); PDB ?Main@CFishCompCompetitor@CV_FishingCompetitionScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CFishCompCompetitor@@QAEXXZ`; this source now defines the PDB member (outer stand-in CV_FishingCompetitionScript moved into NScript); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_PHASE1_GUARD_PASS29                       // EScriptAIPriority.h: the five enumerators
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_PHASE1_GUARD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EHeroAbility.h"
#include "engine/ETextGroupSelectionMethod.h"
inline CScriptThing::~CScriptThing() {}
CCharString __fastcall GFIntToCharString(long value);                   // 0x0099F830
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);   // 0x0099F600
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
long __fastcall GFCharStringToInt(const CCharString& text);   // 0x0099E7F0
float __fastcall GetSquaredDistanceBetweenThings(const CScriptThing& a, const CScriptThing& b);   // 0x00CBE583
void __fastcall FadeOutAndKillEntity(const CScriptThing& thing, float seconds, bool kill, bool removeOnFade);   // Naming NF194 (q6466 / q6518): Ego_r / FableWin ?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z (engine/fable_script_fade.h order)   // 0x00CBE716
struct CMovieStorage { void* Words[4]; };              // raw frame storage of one movie handle (0x10 bytes)
inline void* operator new(unsigned int, void* where) { return where; }   // placement form: the handle is destroyed by hand
FABLE_FORCEINLINE void DestroyMembers(CScriptGameResourceObjectMovieBase& movie)
{
#pragma inline_depth(0)   // retail calls ~CCountedPointer 0x006E7AB0 here instead of expanding it
    movie.PImp.CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();
#pragma inline_depth()
    movie.CScriptGameResourceObjectBase::~CScriptGameResourceObjectBase();
}

namespace NScript {
class CV_FishingCompetitionScript {
public:
    unsigned char _pad0[0x4f];
    bool  CompetitorsAttacked;                          // +0x4f
    bool  CompetitorsJustGotAttacked;                   // +0x50
    unsigned char _pad1[0x54 - 0x51];
    long  AttackCounter;                                // +0x54
    unsigned char _pad2[0x60 - 0x58];
    bool  DoneIntro;                                    // +0x60
    unsigned char _pad3[0x64 - 0x61];
    long  PrizeNumber;                                  // +0x64
    unsigned char _pad4[0x74 - 0x68];
    long* SizeComment;                                  // +0x74 (vector<long> _M_start)
public:
    class CFishCompCompetitor;       // the entity class below (naming wave 35)
};
}
using NScript::CV_FishingCompetitionScript;
namespace NScript {
class CV_FishingCompetitionScript::CFishCompCompetitor : public CEntityScriptBase {
public:
    CV_FishingCompetitionScript* ParentClass;           // +0x14
    void*                PMasterData;                   // +0x18
private:
    virtual void Main();                          // PDB ?Main@CFishCompCompetitor@CV_FishingCompetitionScript@NScript@@EAEXXZ
};
}

void NScript::CV_FishingCompetitionScript::CFishCompCompetitor::Main()
{
    CCharString myName = Me.GetDataString();
    long myID = GFCharStringToInt(myName);
    Game->EntityAttachToScript(Me, Game->GetActiveQuestName());
    Game->SetThingPersistent(Me, true);
    if (ParentClass->CompetitorsAttacked) {
        if (IsActiveThreadTerminating())
            return;
        Game->RemoveThing(Me, false, true);
    }
    while (!ParentClass->CompetitorsAttacked) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return;
            ParentClass->CompetitorsAttacked = true;
            ParentClass->CompetitorsJustGotAttacked = true;
        } else if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating())
                return;
            CCharString line = "TEXT_QST_B15_FISHER" + myName;
            if (ParentClass->AttackCounter > 0) {
                if (IsActiveThreadTerminating())
                    return;
                line = line + "_SCARED";
            } else if (!ParentClass->DoneIntro) {
                if (IsActiveThreadTerminating())
                    return;
                line = line + "_INTRO";
            } else if (ParentClass->SizeComment[myID] < ParentClass->PrizeNumber) {
                if (IsActiveThreadTerminating())
                    return;
                ParentClass->SizeComment[myID] = ParentClass->PrizeNumber;
                {
                    long* comments = ParentClass->SizeComment;
                    line = line + "_FISHCOMMENT_" + GFIntToCharString(comments[myID]);
                }
            } else {
                if (IsActiveThreadTerminating())
                    return;
                line = line + "_TIP";
            }
            CScriptGameResourceObjectScriptedThingBase competitor;
            if (competitor.IsValid())
                competitor.Release();
            while (!Game->StartScriptingEntity(Me, competitor, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
            CMovieStorage movieStorage;
            CScriptGameResourceObjectMovieBase& movie = *new (&movieStorage) CScriptGameResourceObjectMovieBase;
            Game->StartMovieSequence("", movie);
            CGameScriptInterfaceBase* game = Game;
            game->PauseAllNonScriptedEntities(true);
            bool alive = Game->GetHealth(competitor.GetScriptThing()) > 0.0f;
            if (alive) {
                competitor.Speak(Game->GetHero(), line, GROUP_SELECT_RANDOM_NO_REPEAT, false, true, false);
                while (competitor.IsPerformingScriptTask()) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) {
                        game->PauseAllNonScriptedEntities(false);
                        DestroyMembers(movie);
                        return;
                    }
                }
                if (IsActiveThreadTerminating()) {
                    game->PauseAllNonScriptedEntities(false);
                    DestroyMembers(movie);
                    return;
                }
            }
            game->PauseAllNonScriptedEntities(false);
            DestroyMembers(movie);
        }
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetAsScared(Me, true);
}
namespace {
// Emission helper: with a direct call to the destructor in the unit VC7.1 writes the implicit one, and the deleting one with it expanded, as their homes 0x006E7B80 and 0x006E7BD0 have them.
// 0x006E7B80 has the global function of this name and type.
void DestroyOne(CScriptGameResourceObjectMovieBase* movie)
{
    movie->CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase();
}
}
