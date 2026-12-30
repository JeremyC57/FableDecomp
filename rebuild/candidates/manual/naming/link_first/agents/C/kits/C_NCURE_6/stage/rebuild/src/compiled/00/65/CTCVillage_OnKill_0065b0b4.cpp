// CTCVillage::OnKill() -- restart game time if the village had stopped it, then reset the fine dialogue of the live hero (CTCFineDialogue, component 243)
// Leaf: ?OnKill@CTCVillage@@UAEXXZ
// Retail: Fable.exe @ 0x0065B0B4, 142 bytes; size TU (unaligned entry): `optimize("s",on)`.
// Callees: CTCBase::GetWorld() 0x00686A70; CGameTimeManager::SetTimeAsStopped(bool, long*) 0x006BBE30 (the world's +0x1c);
//          CTCBase::GetPlayerManager() 0x00686D40; CPlayerManager::GetMainPlayer() 0x00449970; CPlayer::GetPControlledCreature()
//          0x00487DC0; IS_THING_ALIVE<CThing*>(CThing* const&) 0x0043DBD0 (__fastcall); std::bitset<>::test(size_t) const
//          0x00410DE0 (interface 243); CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inlined GetTC);
//          CTCFineDialogue::Reset() 0x007E2780 (name in all three PDBs).
// Layout: retail CTCVillage = PDB minus 0x8c from Initialised: TimeIsPaused +0x90 (PDB +0x11c), TimeStopIndex +0x9c (PDB
//         +0x128).
// Shape: the flag is reached through a reference local (`lea eax,[esi+90h]` once); the hero's word [ebp-4], whose address
//        IS_THING_ALIVE takes, holds the GetTC key later (edi = 243).
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#define FABLE_RETAIL_CTCBASE_GETWORLD
#define FABLE_RETAIL_CWORLD_TYPED_MEMBERS
#define FABLE_RETAIL_CWORLD_GAMETIME
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCVILLAGE_ONKILL
#define FABLE_RETAIL_CTCFINEDIALOGUE_RESET
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCFineDialogue.h"
#include "engine/ThingAlive.h"
#include "engine/CTCVillage.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)
#endif

void CTCVillage::OnKill()
{
    bool& paused = TimeIsPaused;
    if (paused) {
        paused = false;
        GetWorld().GetGameTimeManager().SetTimeAsStopped(false, TimeStopIndex);
    }
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    CTCFineDialogue* dialogue;
    if (IS_THING_ALIVE(hero) && hero->GetTC(TCI_FINE_DIALOGUE, &dialogue))
        dialogue->Reset();
}
