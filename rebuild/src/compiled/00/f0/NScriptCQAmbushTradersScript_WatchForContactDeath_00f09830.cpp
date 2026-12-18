// Levers: the 0x00F09950 twin shape (for(;;), terminate check first); in-body `#pragma inline_depth(0)` around the two flag-block terminate returns gives the one out-of-line ~CScriptThing (0x004AA840) retail calls there, the loop exit and the hit-block return keep the two inlined copies.
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md). Pragma-free spellings tried: FORCEINLINE dtor 304 B, plain inline dtor 151 B.
// CQ_AmbushTradersScript::WatchForContactDeath(CScriptThing) -- spawned per bandit contact: each frame, when the contact is killed (by anyone) set ContactDead, or BanditContactKilledBeforeQuestEnd once the contact intro is done; the watch keeps running.
// Leaf: ?WatchForContactDeath@CQ_AmbushTradersScript@NScript@@QAEXVCScriptThing@@@Z
// Name: Ego_r.pdb + FableWin.pdb (register_scripts.obj S_GPROC32 0x00F86C90 / FableWin 0x0363E170); spawned as "WatchForContactDeath" (0x012F8144) by CAT_BanditContact::Init 0x00F09775, which stores 0x00F09830 as the thread's member function.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F09830, 278 bytes (288 with padding), `ret 0Ch` (the by-value CScriptThing).
// Callees: CCharString(const char*, long) 0x0099EBF0 ("" 0x0122D70E) / ~CCharString 0x0099EAE0, CScriptBase::IsActiveThreadTerminating 0x00CB7940,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, ~CScriptThing 0x004AA840 (out of line); the thing's implementation slot 18 MsgIsKilledBy
//   (+0x48) behind the inlined null-safe wrapper; through Game (+0x40) NewScriptFrame (slot 7).
// Layout (retail = Ego_r.pdb - 0x14): ContactDead +0x55, BanditContactIntroComplete +0x67, BanditContactKilledBeforeQuestEnd +0x68.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
FABLE_FORCEINLINE CScriptThing::~CScriptThing() {}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& killer) const
{
    if (!PImp.Data)
        return false;
    return PImp->MsgIsKilledBy(killer);
}
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_DEATH_WATCH_PASS32
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#include "engine/CQ_AmbushTradersScript.h"

void NScript::CQ_AmbushTradersScript::WatchForContactDeath(CScriptThing contact)
{
    for (;;) {
        if (IsActiveThreadTerminating())
            return;
        if (contact.MsgIsKilledBy("")) {
            if (IsActiveThreadTerminating())
                return;
            if (!BanditContactIntroComplete) {
#pragma inline_depth(0)
                if (IsActiveThreadTerminating())
                    return;
#pragma inline_depth()
                ContactDead = true;
            } else {
#pragma inline_depth(0)
                if (IsActiveThreadTerminating())
                    return;
#pragma inline_depth()
                BanditContactKilledBeforeQuestEnd = true;
            }
        }
        Game.NewScriptFrame();
    }
}
