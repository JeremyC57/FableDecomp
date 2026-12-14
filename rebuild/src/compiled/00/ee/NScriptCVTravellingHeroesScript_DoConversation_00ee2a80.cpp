// CV_TravellingHeroesScript::DoConversation(long line) -- play one line of the Thunder conversation from the script def: the speaker says the dialogue to the hero, the named actor (Thunder/Whisper -> rival, Boy, Girl) plays its animation after the def's delay unless the Thunder scene has started, then wait out the conversation and remove it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE2A80, 0x325 bytes, `ret 4`.
// Callees: CCharString(const CCharString&) 0x0099EC30 / operator!=(const char*) 0x0099E960 / ~ 0x0099EAE0, Compare 0x00411570
//   (defined here under auto_inline(off): with the body in the TU VC7.1 knows it writes no memory and keeps the actor's PData
//   in esi across the four compares, as retail; declared extern it reloads the string after every call), CBaseClass()
//   0x0099A2D0, ~CScriptThing 0x004AA840, IsActiveThreadTerminating 0x00CB7940; Game slots 7, 70 GetHero, 72
//   GetThingWithScriptName, 364/365/366 conversation add, 367 RemoveConversation, 368 IsConversationActive, 376 Pause; the
//   actor handle's slot 18 (+0x48) animation call (descriptive name).
// Data: script def 0x0143E90C TH_ThunderConv_Speaker / _Dialogue / _Actor / _Animation / _AnimDelay vectors at +0x92c..+0x95c.
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, seh_Rival +0x48, seh_Girl +0x58, seh_Boy +0x68, ThunderKidsTalking +0x78,
//   ThunderSceneStarted +0x79.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
//   NF326 one-definition respell: the body in the shape of the self row 0x004AA8D0 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
//   NF326 one-definition respell: the body in the shape of the self row 0x004AB150 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00ee2a80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
