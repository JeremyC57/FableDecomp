// NScript::CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit(CScriptThing whisper) -- while the thread runs and Whisper is
// Inline-budget: #pragma inline_depth(0) around the hit-branch terminate return, the one site retail calls ~CScriptThing 0x004AA840 (precedent 0x00F09830).
//   alive: keep her topped up (+1 health), and when the hero hits her (a plain hit, or any special ability that is not the
//   heal-life spell) put her back in the hero faction and have her complain to the hero ("hit me" line), then pause 3 s.
// Leaf: ?CheckToSeeIfWhisperHit@CQ_HobbeToothContestScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: none
//
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D9D650, 667 bytes, `ret 0xc` (the by-value thing is destroyed by the callee).
// Identity: Ego_r.pdb / FableWin.pdb ?CheckToSeeIfWhisperHit@CQ_HobbeToothContestScript@NScript@@QAEXVCScriptThing@@@Z;
//   spawned from CQ_HobbeToothWhisper::Init 0x00D9D4F0 (CSpawnedFunc1<CQ_HobbeToothContestScript, CScriptThing>).
// Callees: IsActiveThreadTerminating 0x00CB7940; CCharString 0x0099EBF0 / ~ 0x0099EAE0; ~CScriptThing 0x004AA840 (the
//   hit-branch terminate return; the other exits expand it: vptr 0x01238C8C, counted release, operator delete 0x00BFE9BC,
//   ~CBaseClass 0x0099A2E0); CScriptThing slots 21 MsgIsHitBy, 41 MsgIsHitBySpecialAbilityFrom, 42
//   MsgIsHitByAnySpecialAbilityFrom, 75 IsAlive (on the pimpl, inline forwarders); Game slots 7 NewScriptFrame, 70 GetHero,
//   265 ModifyThingHealth, 364 AddNewConversation, 365 AddPersonToConversation, 366 AddLineToConversation, 376 Pause, 601
//   EntitySetInFaction.
// Shape: the loop is `for (;;) { if (IsActiveThreadTerminating()) return; ... }` (the `while (!terminating)` spelling lays the
//   expanded destructor tails out in another order); the hit test as the landed CWillWhisper::Main 0x00D68810 (three conditional CCharString temporaries, flag word in
//   ebx, materialised as a bool); the hit branch's terminate return sits under `#pragma inline_depth(0)` (retail calls
//   0x004AA840 there), as the landed CQ_AmbushTradersScript::WatchForContactDeath 0x00F09830.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/EHeroAbility.h"
#include "engine/CScriptThing.h"
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
// The three forwarders in the shape of their landed self rows 0x004AAB30 / 0x004AAD40 / 0x004AAD20 (pick-any COMDATs equal).
inline bool CScriptThing::MsgIsHitBy(const CCharString& hitter) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsHitBy(hitter);
}
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& hitter) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsHitByAnySpecialAbilityFrom(hitter);
}
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility ability, const CCharString& hitter) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsHitBySpecialAbilityFrom(ability, hitter);
}
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#include "engine/CQ_HobbeToothContestScript.h"

void NScript::CQ_HobbeToothContestScript::CheckToSeeIfWhisperHit(CScriptThing whisper)
{
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (!whisper.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            return;
        }
        Game.ModifyThingHealth(whisper, 1.0f, false);
        if (whisper.MsgIsHitBy("SCRIPT_NAME_HERO")
            || (whisper.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO")
                && !whisper.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth()
            Game.EntitySetInFaction(whisper, "FACTION_HERO");
            long conversation = Game.AddNewConversation(whisper, false, false);
            Game.AddPersonToConversation(conversation, Game.GetHero());
            Game.AddLineToConversation(conversation, "TEXT_QST_035_WHISPER_HIT_ME_10", false, whisper, Game.GetHero());
            Game.Pause(3.0f);
        }
        Game.NewScriptFrame();
    }
}
