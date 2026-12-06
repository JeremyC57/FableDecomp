// CWorld::EAControlledCreatureBlockEnd(const CGameEvent* event) -- game-event action: the main player's live controlled creature stops
//   blocking (its combat component's UnsetBlocking)
// Leaf: ?EAControlledCreatureBlockEnd@CWorld@@QAEXPBVCGameEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062B000, 110 bytes, thiscall `ret 4`: GetPlayer 0x0049D850 (esi), GetPControlledCreature 0x00487DC0
//   (edi), CPlayer::IsMainPlayer 0x00487520 (out of line), the null / Dead-bit (+0x91) tests, the TCI_COMBAT (48) bit of UsingComponents
//   (`test dword ptr [edi+24h],10000h`), LowerBound 0x0040F020 with the key in the dead event slot, the end-or-greater choice, then
//   CTCCombat::UnsetBlocking 0x007338A0.
// Identity: Ego_r.pdb + FableWin.pdb ?EAControlledCreatureBlockEnd@CWorld@@QAEXPBVCGameEvent@@@Z; the landed CMainGameComponent::EventDispatch
//   initialiser 0x0121B9B0 binds it (reloc_bindings.tsv). Callees bound: ?IsMainPlayer@CPlayer@@QBE_NXZ, ?UnsetBlocking@CTCCombat@@QAEXXZ.
// Model: engine/CWorld.h (_EVENTACTIONS GetPlayer, _EVENTDISPATCH), engine/CPlayer.h (_ISMAINPLAYER_OUTOFLINE), engine/CGameEvent.h,
//   engine/ThingAlive.h IS_THING_ALIVE, engine/CThing.h GetTC (GETTC_EXPANDED), engine/CTCCombat.h (the default flat branch with the new declaration-only opt-in FABLE_RETAIL_CTCCOMBAT_FLAT_UNSETBLOCKING; the retail
//   branch needs the whole combat include set).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCCOMBAT_FLAT_UNSETBLOCKING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE
#define FABLE_RETAIL_CGAMEEVENT_DATAPACKAGE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_EVENTACTIONS
#define FABLE_RETAIL_CWORLD_EVENTDISPATCH
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCCombat.h"
#include "engine/EPlayerMode.h"
#include "engine/CGameEvent.h"
#include "engine/CPlayer.h"
#include "engine/CWorld.h"

void CWorld::EAControlledCreatureBlockEnd(const CGameEvent* event)
{
    CPlayer* player = GetPlayer(event->GetPlayerNumber());
    CThingPlayerCreature* hero = player->GetPControlledCreature();
    CTCCombat* combat;
    if (player->IsMainPlayer() && IS_THING_ALIVE(hero) && hero->GetTC(TCI_COMBAT, &combat))
        combat->UnsetBlocking();
}