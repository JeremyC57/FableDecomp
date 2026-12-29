// Leaf: ?OpenShoppingInterface@CTCShop@@QAEXXZ
// CTCShop::OpenShoppingInterface() -- tell the hero's shopping component which shop it is in, then queue game event 0x1a (open the shopping interface, payload 0xc) for the main player
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00773B20, 210 bytes (plain `ret`, /GS cookie 0x0139C8A8).
// Callees: CTCBase::PeekComponent @ 0x00686D60 (CMainGameComponent +0x1c PPlayerManager, Ego_r.pdb), CPlayerManager::GetMainPlayer
// const @ 0x00449960, CPlayer::GetPControlledCreature @ 0x00487DC0, the const-less interface LowerBound @ 0x0040F020, the interface 0x17
// component's shop setter @ 0x005BC4CB (`mov [ecx+0B8h],arg ; ret 4`, earlier given a made-up shop-setter name -- the manifest's
// CObservable::AddExclusiveObserver is propagated), CGameEvent::AddData @ 0x009F1760, CTCBase::PeekPlayerManager const
// @ 0x00686D50, CPlayerManager::GetMainPlayerNumber @ 0x00449700, CMainGameComponent::AddGameEvent @ 0x0041649C on
// CMainGameComponent::Get() 0x013B86A0, __security_check_cookie @ 0x00BFE9F9.
// Layout: CThing dead flag bit 0 of +0x91, interface bitset +0x20 (0x17 = bit 23 of the first word), interface map +0x44;
// CGameEvent as the landed CTCWife::SendPauseEvent 0x006CEBF0 (40 bytes).
// Shape: the out-parameter GetTC lookup (FABLE_RETAIL_CTHING_GETTC_EXPANDED: leaves the component in eax before `mov ecx,eax`); the event payload is an inline by-value
// AddULONG (its value homed in the frame word below the event) written before the player number.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDULONG
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_SETBUILDINGTHING
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_OPENSHOPPINGINTERFACE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCShop.h"
#include "engine/ThingAlive.h"

void CTCShop::OpenShoppingInterface()
{
    CThingPlayerCreature* hero = PeekComponent().PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
    NInventory::CTCInventoryBase* shopping;
    if (IS_THING_ALIVE(hero) && hero->GetTC(TCI_INVENTORY_TRADE, &shopping))
        shopping->SetBuildingThing(ParentThing);
    CGameEvent event(0x1a);
    event.AddULONG(0xc);
    event.SetPlayer(PeekPlayerManager().GetMainPlayerNumber());
    CMainGameComponent::Get()->AddGameEvent(event);
}
// Naming (CX1 link-first, 2026-12-19): callee 0x005BC4CB is ?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z (Ego_r.pdb 0x0061F351 + FableWin.pdb 0x02368B5D; writes pBuildingThing +0xB8); the row's earlier made-up component class and setter names are in no PDB.
