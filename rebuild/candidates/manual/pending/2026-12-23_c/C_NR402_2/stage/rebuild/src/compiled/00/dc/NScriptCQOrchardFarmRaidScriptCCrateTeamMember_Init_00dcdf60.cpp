// NScript::CQ_OrchardFarmRaidScript::CCrateTeamMember::Init() -- sort the member into the bandit team (script name "BanditTeamMember") or the guard team, set its faction (friendly to the hero when its team is the hero's, otherwise hostile with a red minimap orb, no emote icon and, for bandits, not turncoatable) and its data string, join its team manager (member count, state-0 counter), reset both AI states to 2 and clear the patrol target
// Leaf: ?Init@CCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DCDF60, 710 bytes (720 with padding), plain `ret`.
// Callees: CScriptThing::GetName (slot 1, +4, 0x004AA8B0) and SetDataString (slot 4, +0x10, 0x004AA930) on the member's own
//   thing, Compare 0x00411570 (`__fastcall`, the inlined CCharString equality), CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CBaseClass 0x0099A2D0 / ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, and through the
//   game script interface at +4: GetHero (slot 70), MiniMapAddMarker (350), EntitySetAsDisplayingEmoteIcon (530),
//   EntitySetThingAsAllyOfThing (599), EntitySetInFaction (601), SetIsThingTurncoatable (744).
// Layout: engine/CQ_OrchardFarmRaidScript.h, CCrateTeamMember: Game +4, Me +8, ParentClass
//   +0x14, CurrentAIState +0x1c, PreviousAIState +0x20, TeamID +0x24, MemberState +0x28, MyTeam +0x2c, ThingToPatrolTo +0x30;
//   CQ_OrchardFarmRaidScript (Ego_r.pdb - 0x18): HeroTeam +0x78, Teams[2] (64-byte CCrateTeamManager) +0x8c.
// Shape: the name test is the inlined CCharString == literal (null block: the strcmp intrinsic against "" as `repe cmpsb`
//   branching on its flags; else Compare and `? false : true`, whose byte is homed in the frame); TeamID is stored on both
//   arms and reloaded; inside the bandit arm `TeamID == HeroTeam` folds to `cmp [HeroTeam],1`; every faction / marker /
//   data string is an implicit CCharString temporary built before the interface is loaded (the shared `push -1` is hoisted
//   above the branch); the interface vtable is cached across GetHero(); MemberState = 0 folds the counter index; the patrol
//   target is cleared by assigning a default CScriptThing temporary through the inline counted-pointer operator=.
// Naming wave 35: identity Anniversary wave 2026-11-04 (high): vtable 0x012DB364 slot 2; Anniversary RTTI NScript::CQ_OrchardFarmRaidScript::CCrateTeamMember (string-literal match, validated 257/258); PDB name set has the Init member of NScript::CQ_OrchardFarmRaidScript::CCrateTeamMember; slot layout from named TLC siblings; function referenced by this vtable only (2026-11-04_anniversary/labels_high.tsv); PDB ?Init@CCrateTeamMember@CQ_OrchardFarmRaidScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
#include <string.h>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
void operator delete(void* p);                              // 0x00BFE9BC (MSVCR71)

#include "engine/CCountedPointer.h"

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

#define FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CCRATETEAMMEMBER_MAIN
#include "engine/CQ_OrchardFarmRaidScript.h"
void NScript::CQ_OrchardFarmRaidScript::CCrateTeamMember::Init()
{
    if (Me.GetName() == "BanditTeamMember")
        TeamID = 1;
    else
        TeamID = 0;
    if (TeamID == 1) {
        if (TeamID == ParentClass->HeroTeam) {
            Game->EntitySetInFaction(Me, "FACTION_BANDITS_FRIENDLY");
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
        } else {
            Game->EntitySetInFaction(Me, "FACTION_BANDITS");
            Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
            Game->SetIsThingTurncoatable(Me, false);
            Game->EntitySetAsDisplayingEmoteIcon(Me, false);
        }
        Me.SetDataString("BANDIT");
    } else {
        if (TeamID == ParentClass->HeroTeam) {
            Game->EntitySetInFaction(Me, "FACTION_VILLAGERS");
            Game->EntitySetThingAsAllyOfThing(Me, Game->GetHero());
        } else {
            Game->EntitySetInFaction(Me, "FACTION_GUARDS_ENEMY");
            Game->MiniMapAddMarker(Me, "HUD_ORB_RED_SMALL");
            Game->EntitySetAsDisplayingEmoteIcon(Me, false);
        }
        Me.SetDataString("GUARD");
    }
    MyTeam = &ParentClass->Teams[TeamID];
    ++MyTeam->MemberCount;
    CurrentAIState = 2;
    PreviousAIState = 2;
    MemberState = 0;
    ++MyTeam->StateCounter[MemberState];
    ThingToPatrolTo = CScriptThing();
}
