// CombatDialogueManager::IsSpeechAllowed(const CThingCreatureBase& creature) const -- no while another talker is alive; otherwise only if the hero is alive, the creature is one of the things that put its stealth component in danger, and enough seconds have passed since the last speech and the last battle cry
// Leaf: ?IsSpeechAllowed@CombatDialogueManager@@QBE_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe @ 0x008AF5F0, 239 bytes, `__fastcall`, `ret 4` (Ego_r.pdb ?IsSpeechAllowed@CombatDialogueManager@@QBE_NABVCThingCreatureBase@@@Z;
// called by the landed PlayBattleCry 0x008AF850).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (x2), CPlayerManager::GetMainPlayer 0x00449970 (g_pWorld+0x1C),
// CPlayer::GetPControlledCreature 0x00487DC0, the const CVectorMap::LowerBound(const long&) 0x004365B0 (inline GetInterface, type 0x36 =
// bit 22 of CThing+0x24, TCI_STEALTH: the inline CThing::PeekTC<const CTCStealth>), CTCStealth::IsDangerThing(const CThing&) const 0x00747450,
// CMainGameComponent::GetCurrentWorldFrame 0x004167C8 on CMainGameComponent::Get() 0x013B86A0; CMainGameComponent::GetConstantFPS() 0x01375550.
// Layout (retail): PDialogueDef +0x0C, PCurrentTalker +0x10, LastSpeechFrame +0x1C, LastBattleCryFrame +0x20;
// CCombatDialogueDef MinTimeBetweenSpeech +0x3C, MinDelayAfterBattleCry +0x44 (PDB +0x40/+0x48).
// Shape: `(float)CMainGameComponent::GetConstantFPS()` written at each use keeps one fild and two `fdiv` (a float local turns them into a
// reciprocal multiply); the two time tests as one `!(a < x) && !(b < y)` guard on `return true` give retail's `jnp fail`
// with the success path falling through (two `if (a < x) return false;` invert the first branch).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_CTCSTEALTH_STATTYPE
#define FABLE_RETAIL_COMBATDIALOGUEMANAGER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCStealth.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CCombatDialogueDef.h"
#include "engine/CombatDialogueManager.h"

bool CombatDialogueManager::IsSpeechAllowed(const CThingCreatureBase& creature) const
{
    if (PCurrentTalker.Get() && !PCurrentTalker->IsDead())
        return false;
    CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (!IS_THING_ALIVE(hero))
        return false;
    const CTCStealth* stealth;
    if (!hero->PeekTC(&stealth))
        return false;
    if (!stealth->IsDangerThing(creature))
        return false;
    long frame = CMainGameComponent::Get()->GetCurrentWorldFrame();
    if (!((frame - LastSpeechFrame) / (float)CMainGameComponent::GetConstantFPS() < PDialogueDef->MinTimeBetweenSpeech)
        && !((frame - LastBattleCryFrame) / (float)CMainGameComponent::GetConstantFPS() < PDialogueDef->MinDelayAfterBattleCry))
        return true;
    return false;
}
