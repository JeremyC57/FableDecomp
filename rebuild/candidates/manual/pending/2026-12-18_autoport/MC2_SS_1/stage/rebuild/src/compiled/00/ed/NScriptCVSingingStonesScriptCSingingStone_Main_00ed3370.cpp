// Leaf: ?Main@CSingingStone@CV_SingingStonesScript@NScript@@EAEXXZ
// Inline-budget: #pragma inline_depth(0) round the first loop's camera wait and its terminate checks: there retail calls ~CScriptThing 0x004AA840 out of line for the speak marker, and push_back 0x008ADF90 / ~CScriptThing for the effect; it expands all of them in the hit branch (precedent 0x00F09830, 0x00D9D650).
// NScript::CV_SingingStonesScript::CSingingStone::Main() -- the stone's entity thread: on a reload in the middle of a tune, wait until the hero is
// near (35) and the stone on screen, then relight it if it is already in the hero's play list; after that, each time the hero strikes it (any
// hit or any special ability except Heal Life), if it is not yet in the list, the speak marker sings its note (TEXT_QST_060_NAME_A..D), the
// stone is appended to the play list and a MARKTELEPORTER "StonesEffect" is created 1 above it and kept in the script's EffectList.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ED3370, 1584 bytes: code to 0x00ED398F, the 4-entry switch table 0x00ED3990..0x00ED399F.
// Identity: Ego_r.pdb ?Main@CSingingStone@CV_SingingStonesScript@NScript@@EAEXXZ, CSingingStone vtable 0x012F2C1C slot 1 (0 sdd 0x00ED2890, 2 Init 0x00ED14E0; manifest gap
//   after WatchForCompleteTune 0x00ED2BB0).
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30,
//   IsDistanceBetweenThingsUnder 0x00CBE2FF, ~CScriptThing 0x004AA840, vector<CScriptThing>::push_back 0x008ADF90 / _M_insert_overflow
//   0x008AD5F0, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC; interface slots 7 NewScriptFrame, 70 GetHero, 77
//   GetNearestWithScriptName, 100 CreateEffect, 364..366 conversation, 421 IsCameraPosOnScreen; CScriptThing slots 6 GetPos, 21 / 41 / 42.
// Layout: MyStoneNumber +0x1C, ParentClass +0x14 -> CurrentPlayListIndex +0x48, YourPersonalPlayList +0x6C, EffectList +0x7C.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26   // the inline push_back's _M_insert_overflow 0x008AD5F0 copy: its __fastcall
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N                     //   __uninitialized_copy / __uninitialized_fill_n callees (retail 272 B)
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_SINGINGSTONESSCRIPT_CSINGINGSTONE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CV_SingingStonesScript.h"
#include "engine/CGameScriptInterfaceBase.h"
enum EHeroAbility { HERO_ABILITY_NULL=0, HERO_ABILITY_HEAL_LIFE_SPELL=14 };
inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing&, const CScriptThing&, float);   // 0x00CBE2FF

void NScript::CV_SingingStonesScript::CSingingStone::Main()
{
    CScriptThing speak_marker = Game->GetNearestWithScriptName(Me, "SpeakMarker");
    for (long i = 0; i < ParentClass->CurrentPlayListIndex; ++i) {
        if (ParentClass->YourPersonalPlayList[i] == MyStoneNumber) {
            if (IsActiveThreadTerminating()) return;
#pragma inline_depth(0)
            while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 35.0f) || !Game->IsCameraPosOnScreen(Me.GetPos())) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
            }
            if (IsActiveThreadTerminating()) return;
#pragma inline_depth()
            ParentClass->EffectList.push_back(Game->CreateEffect("MARKTELEPORTER", Me.GetPos() + C3DVector(0.0f, 0.0f, 1.0f), "StonesEffect", 0.0f, false, false));
        }
    }
    for (;;) {
        if (IsActiveThreadTerminating()) return;
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return;
            bool already = false;
            for (long i = 0; i < ParentClass->CurrentPlayListIndex; ++i) {
                if (ParentClass->YourPersonalPlayList[i] == MyStoneNumber) {
                    if (IsActiveThreadTerminating()) return;
                    already = true;
                }
            }
            if (!already) {
                if (IsActiveThreadTerminating()) return;
                long conversation = Game->AddNewConversation(speak_marker, true, true);
                Game->AddPersonToConversation(conversation, Game->GetHero());
                switch (MyStoneNumber) {
                case 0: Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_A", false, speak_marker, Game->GetHero()); break;
                case 1: Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_B", false, speak_marker, Game->GetHero()); break;
                case 2: Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_C", false, speak_marker, Game->GetHero()); break;
                case 3: Game->AddLineToConversation(conversation, "TEXT_QST_060_NAME_D", false, speak_marker, Game->GetHero()); break;
                }
                ParentClass->YourPersonalPlayList[ParentClass->CurrentPlayListIndex] = MyStoneNumber;
                ParentClass->CurrentPlayListIndex++;
                ParentClass->EffectList.push_back(Game->CreateEffect("MARKTELEPORTER", Me.GetPos() + C3DVector(0.0f, 0.0f, 1.0f), "StonesEffect", 0.0f, false, false));
            }
        }
        Game->NewScriptFrame();
    }
}
