#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
// CV_TravellingHeroesScript::DoConversation(long line) -- play one line of the Thunder conversation from the script def: the speaker says the dialogue to the hero, the named actor (Thunder/Whisper -> rival, Boy, Girl) plays its animation after the def's delay unless the Thunder scene has started, then wait out the conversation and remove it
// Leaf: ?DoConversation@CV_TravellingHeroesScript@NScript@@QAEXJ@Z
// Flags: /O2 /Oy /W3
// Ego_r and FableWin give the public method name and the CScriptDef
// vectors. The delay and four strings share a line index. Game is the
// interface reference at +0x40. PlayAnimation uses slot 18 of a handle.
// Inline-budget: actor inequality is out of line. Four literal
// comparisons expand the null arm, calling CBasicString<char>::Compare.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_TRAVELLING_HEROES_CONVERSATION_PASS33
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#include "fable_compiler.h"
#include <string.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() { }
// NF326 one-definition respell: the body in the shape of the self row 0x004AA8D0 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
inline CCharString CScriptThing::GetDefName() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullString; return imp->GetDefName(); }

inline bool CScriptThing::IsNull() const { const CScriptThing* imp = PImp.Data; return imp == 0 || imp->IsNull(); }
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_def_global.h"
#include "engine/CV_TravellingHeroesScript.h"

void NScript::CV_TravellingHeroesScript::DoConversation(long line)
{
    CCharString speaker = pGlobalScriptDef->TH_ThunderConv_Speaker[line];
    CCharString dialogue = pGlobalScriptDef->TH_ThunderConv_Dialogue[line];
    CCharString actor = pGlobalScriptDef->TH_ThunderConv_Actor[line];
    CCharString animation = pGlobalScriptDef->TH_ThunderConv_Animation[line];
    float delay = pGlobalScriptDef->TH_ThunderConv_AnimDelay[line];
    CScriptThing speakerThing = Game.GetThingWithScriptName(speaker);
    CScriptThing unused;
    long conversation = Game.AddNewConversation(speakerThing, false, false);
    Game.AddPersonToConversation(conversation, Game.GetHero());
    Game.AddLineToConversation(conversation, dialogue, false, speakerThing, Game.GetHero());
    if (actor != "NULL") {
        if (IsActiveThreadTerminating())
            return;
        CScriptGameResourceObjectScriptedThingBase* actorHandle = 0;
        if (ScriptTextEquals(actor, "Thunder") || ScriptTextEquals(actor, "Whisper")) {
            if (IsActiveThreadTerminating())
                return;
            actorHandle = &seh_Rival;
        } else if (ScriptTextEquals(actor, "Boy")) {
            if (IsActiveThreadTerminating())
                return;
            actorHandle = &seh_Boy;
        } else if (ScriptTextEquals(actor, "Girl")) {
            if (IsActiveThreadTerminating())
                return;
            actorHandle = &seh_Girl;
        }
        if (actorHandle) {
            if (IsActiveThreadTerminating())
                return;
            Game.Pause(delay);
            if (!ThunderSceneStarted) {
                if (IsActiveThreadTerminating())
                    return;
                actorHandle->PlayAnimation(animation, false, true, false, false, false, false, true);
            }
        }
    }
    while (Game.IsConversationActive(conversation) && !ThunderSceneStarted && !ThunderKidsTalking) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game.RemoveConversation(conversation, false);
}
