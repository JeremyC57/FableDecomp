#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
// Leaf: ?WatchForHeroAttack@CV_AmbushScamScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /W3
// CV_AmbushScamScript::WatchForHeroAttack(CScriptThing target) -- each time the hero hits the target: while it survives count the hit and flag an attack on the trickster (before the ambush; after it, a warning or, past two hits, the real attack) or on the buddy; a first hit that kills it flags the killing blow
// Inline-split: exits wrapped individually; retail's construct is unproven
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E2E520, length 726 bytes, `ret 0Ch` (the by-value CScriptThing).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, Compare 0x00411570 (the inlined CCharString == const char*) and the empty string global 0x0143E8EC,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, ~CScriptThing 0x004AA840 (out of line at the in-loop returns); the
//   thing implementation's slots 1 GetDataString (+0x04), 21 MsgIsHitBy (+0x54), 43
//   MsgIsHitByAnyAggressiveSpecialAbilityFrom (+0xac) behind inlined null-safe wrappers; CGameScriptInterfaceBase slots 7 NewScriptFrame,
//   264 GetHealth. Strings "SCRIPT_NAME_HERO", "AS_Trickster", "AS_Buddy"; 0.0001f 0x0129BA3C.
// Layout: Ego_r.pdb CV_AmbushScamScript minus 0x14 (retail CScriptBase): DoAmbush +0x4f, HeroAttackOnBuddy +0x64,
//   HeroAttackOnTricksterBeforeAmbush +0x65, HeroAttackOnTricksterAfterAmbush +0x66, HeroAttackOnTricksterKillingBlow
//   +0x67, HeroAttachOnTricksterWarning +0x69, HitCount +0x74. CScriptThing as the landed
//   CV_TalentlessBardScript::WatchForAttack 0x00ED9790; the string == as CV_ChapelOfEvilScript::WatchForInsideChapel.
// Shape: generated script code; `for (;;)` with the terminate return first; ~CScriptThing is plain inline and the two
//   terminate checks are `do { if (...) return; } while (0);`, so VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md) expands exactly retail's two exit copies. Compare has
//   its landed body in this TU under auto_inline(off) (as CTCCameraPointScriptedSpline::HasMessage 0x0075D2B0), so the
//   thing's data pointer stays in ebp across it. The killed-after-ambush arm calls IsActiveThreadTerminating and returns
//   either way (VC merges the two out-of-line exits).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (?NullString@CScriptThing@@1VCCharString@@A, the
//   engine/CScriptThing.h spelling; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09); was g_EmptyCharString.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_SCRIPT_LITERAL_EQUALITY_PASS33
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() {}
inline bool CScriptThing::IsAlive() const {return !PImp.IsNull() && PImp->IsAlive();}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsKilledBy(from); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitBy(from); }
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitByAnyAggressiveSpecialAbilityFrom(from); }
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_AmbushScamScript.h"

void NScript::CV_AmbushScamScript::WatchForHeroAttack(CScriptThing target)
{
    for (;;) {
        do { if (IsActiveThreadTerminating()) return; } while (0);
        if (target.MsgIsHitBy("SCRIPT_NAME_HERO") || target.MsgIsHitByAnyAggressiveSpecialAbilityFrom("SCRIPT_NAME_HERO")) {
            do { if (IsActiveThreadTerminating()) return; } while (0);
            if (Game.GetHealth(target) > 0.0001f) {
                if (IsActiveThreadTerminating())
                    return;
                ++HitCount;
                if (ScriptTextEquals(target.GetName(), "AS_Trickster")) {
                    if (IsActiveThreadTerminating())
                        return;
                    if (DoAmbush) {
                        if (IsActiveThreadTerminating())
                            return;
                        if (HitCount > 2) {
                            if (IsActiveThreadTerminating())
                                return;
                            HeroAttackOnTricksterAfterAmbush = true;
                            IsActiveThreadTerminating();
                            return;
                        }
                        if (IsActiveThreadTerminating())
                            return;
                        HeroAttachOnTricksterWarning = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return;
                        HeroAttackOnTricksterBeforeAmbush = true;
                    }
                } else if (ScriptTextEquals(target.GetName(), "AS_Buddy")) {
                    if (IsActiveThreadTerminating())
                        return;
                    HeroAttackOnBuddy = true;
                }
            } else if (HitCount == 0) {
                if (IsActiveThreadTerminating())
                    return;
                HeroAttackOnTricksterKillingBlow = true;
            }
        }
        Game.NewScriptFrame();
    }
}