// Levers: same for(;;) shape as 0x00F09260, but the hit block does not break: it sets ContactAttackedByHero and falls through to the frame (retail continues the loop); in-body `#pragma inline_depth(0)` around the hit-block terminate return gives the one out-of-line ~CScriptThing.
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// CQ_AmbushTradersScript::WatchForHeroAttackOnContact(CScriptThing) -- spawned per contact: each frame, stop when the contact dies; when the hero hits it (melee or an aggressive special ability) set ContactAttackedByHero and stop
// Leaf: ?WatchForHeroAttackOnContact@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F09950, 437 bytes (448 with padding), `ret 0Ch` (the by-value CScriptThing).
// Spawned as "WatchForHeroAttackOnContact" (0x012F815C) by the setup at 0x00F09689. Twin of 0x00F09260 (Sentry), registers swapped.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0 ("SCRIPT_NAME_HERO" 0x0125D1C8),
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940, ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC,
//   ~CScriptThing 0x004AA840 (out of line); through the interface (+0x40) NewScriptFrame (slot 7); the thing's
//   implementation slots 21 MsgIsHitBy (+0x54), 43 MsgIsHitByAnyAggressiveSpecialAbilityFrom (+0xac), 75 IsAlive
//   (+0x12c) behind the inlined null-safe wrappers.
// Layout (retail = Ego_r.pdb - 0x14): ContactAttackedByHero +0x56.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);        // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
void operator delete(void* p);                              // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
// HP11 (RHP10-3 / RHP9-4): the inline body respelled to the landed EQ form (`PImp->`, as 24 census rows), so the TU's pick-any copy
//   ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z is EQ at 0x004AAB30 (was 20 B, NEQ).
inline bool CScriptThing::MsgIsHitBy(const CCharString& attacker) const { if (!PImp.Data) return false; return PImp->MsgIsHitBy(attacker); }
// NF326 one-definition respell: the body in the shape of the self row 0x004AAD60 (retail's out-of-line copy), so this TU's pick-any COMDAT equals it.
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& attacker) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitByAnyAggressiveSpecialAbilityFrom(attacker); }
// HP11 (R502-2): IsAlive in the landed EQ form of 0x00D7E0C0 / 0x00E20210 (its pick-any copy 28 B, EQ at 0x004AB130; was 21 B, NEQ).
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
struct CQuestScriptBase : CScriptBase {
    CGameScriptInterface* Game;                             // +0x40
    void*                 Data;                             // +0x44
};
namespace NScript {
class CQ_AmbushTradersScript : public CQuestScriptBase {
public:
    unsigned char _pad48[0xe];                             // +0x48 QuestFailed .. ContactDead
    bool          ContactAttackedByHero;                     // +0x56
    void WatchForHeroAttackOnContact(CScriptThing contact);
};
} // namespace NScript
using NScript::CQ_AmbushTradersScript;

void NScript::CQ_AmbushTradersScript::WatchForHeroAttackOnContact(CScriptThing contact)
{
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (!contact.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            break;
        }
        if (contact.MsgIsHitBy("SCRIPT_NAME_HERO") || contact.MsgIsHitByAnyAggressiveSpecialAbilityFrom("SCRIPT_NAME_HERO")) {
#pragma inline_depth(0)
            if (IsActiveThreadTerminating())
                return;
#pragma inline_depth()
            ContactAttackedByHero = true;
        }
        Game->NewScriptFrame();
    }
    if (IsActiveThreadTerminating())
        return;
}