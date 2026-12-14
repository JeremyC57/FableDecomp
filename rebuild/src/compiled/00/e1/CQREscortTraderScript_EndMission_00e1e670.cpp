// NScript::CQR_EscortTraderScript::EndMission() -- close the Greatwood/Orchard Farm route, remove the quest card, then either reward the hero (renown, quest completed) or fail the quest
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E1E670, length 293 bytes, plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CWideString(const wchar_t*)
// 0x0099B6B0 / ~CWideString 0x0099B510, CScriptBase::IsActiveThreadTerminating 0x00CB7940 (twice, one per arm);
// through the game script interface (+0x40, retail vtable 0x01260F0C): MiniMapAllowRouteBetweenRegions (slot 354,
// +0x588, 0x0088E3D0), GetActiveQuestName (slot 655, +0xa3c, 0x00891880, by value), RemoveQuestCardFromHero (slot 294,
// +0x498, 0x008914E0), GiveHeroRenownPoints(long) (slot 161, +0x284, 0x008990C0), SetQuestAsCompleted (slot 288,
// +0x480, 0x00892F80), SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool) (slot 289, +0x484,
// 0x00892FD0). Literals 0x012C5664 "OrchardFarm", 0x012C5650 "GreatwoodEntrance", L"" 0x0122D70C.
// Data: the script def @ 0x0143E90C, EscortTraderRenown at retail +0x9bc (Ego_r.pdb 0xa5c - 4 - 4 per container).
// Layout: Ego_r.pdb NScript::CQR_EscortTraderScript - 0x14: MissionSucceeded +0x48, MissionFailed +0x49.
// Shape: every string is an implicit conversion temporary (built before the interface load, right to left);
// each arm repeats its own IsActiveThreadTerminating early return, sharing one exit block.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00e1e670 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?EndMission@CQR_EscortTraderScript@NScript@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/NScript_CQR_EscortTraderScript.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"

void NScript::CQR_EscortTraderScript::EndMission()
{
    Game->MiniMapAllowRouteBetweenRegions("GreatwoodEntrance", "OrchardFarm", true);
    Game->RemoveQuestCardFromHero(Game->GetActiveQuestName());
    if (!MissionFailed) {
        if (IsActiveThreadTerminating())
            return;
        Game->GiveHeroRenownPoints(pGlobalScriptDef->EscortTraderRenown);
        MissionSucceeded = true;
        Game->SetQuestAsCompleted(Game->GetActiveQuestName(), false, false, false);
    } else {
        if (IsActiveThreadTerminating())
            return;
        Game->SetQuestAsFailed(Game->GetActiveQuestName(), false, L"", false);
    }
}
