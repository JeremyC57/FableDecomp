// CInputProcessQuickAccessItems::CancelQuickAccessCharge() -- the quick-access charge is called off: for a live controlled hero, post game
//   event 0x29 (the charge end) carrying the item index and a zero byte
// Leaf: ?CancelQuickAccessCharge@CInputProcessQuickAccessItems@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0068E3C0, 133 bytes.
// Port (agent DEF39, 2026-12-07, landing def38 skipped adds): onto the shared headers with the landed ProcessInput 0x0068E510's model and
//   body (its object carries this function as a pick-any copy): engine/CInputProcessQuickAccessItems.h (_UPDATE: private, AAE;
//   _PROCESS_PASS26: the private statics), CGameEvent.h, CMainGameComponent.h, CThingPlayerCreature.h, CPlayer.h, ThingAlive.h. Was a
//   row-local CGameEvent / CMainGameComponent / CThingCreatureBase model with the made-up global ?g_QuickAccessChargeSlot@@3JA; the
//   global 0x0137EE78 is ?ItemIndex@CInputProcessQuickAccessItems@@0JA (Ego_d PUB32 data name, one PDB; the landed 0x0068E510 binds it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_QUICKACCESS_PASS26
#define FABLE_RETAIL_CINPUTPROCESSQUICKACCESSITEMS_UPDATE
#define FABLE_RETAIL_CINPUTPROCESSQUICKACCESSITEMS_PROCESS_PASS26
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_REGIONLOAD_ACCESSORS
#define FABLE_RETAIL_CWORLD_DEFINITION_REFERENCE_PASS23
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_DEFAULT_CONSTRUCTOR_PASS26
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CInputProcessQuickAccessItems.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CTCInventory.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CGameEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"

void CInputProcessQuickAccessItems::CancelQuickAccessCharge()
{
 const CThingPlayerCreature* phero=MyPlayer->PeekPControlledCreature();
 if (IS_THING_ALIVE(phero)) {
  CGameEvent game_event(0x29);
  game_event.SetPlayer(phero->GetPlayerNumber());
  game_event.AddSLONG(ItemIndex);
  game_event.AddUBYTE(0);
  CMainGameComponent::Get()->AddGameEvent(game_event);
 }
}
