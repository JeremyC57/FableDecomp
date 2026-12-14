// NPlayerGui::CDrawQuestInfo::NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::Update() -- while the bar is updatable, stop updating it once the living hero lets go of the button held for its mini-game's expression (pick-lock or pick-pocket); always reports success
// Naming wave 18: the interface-presence stand-in CTCBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A568, length 209 bytes, plain `ret` (bool true).
// Callees: CPlayerManager::GetMainPlayer 0x00449970 (CMainGameComponent::Get() 0x013B86A0 +0x1c), CPlayer::GetPControlledCreature
// 0x00487DC0, IS_THING_ALIVE 0x0043DBF0 (`__fastcall`, by reference; a separate instantiation from the CThing* one at
// 0x0043DBD0; its T is unproven -- CThingPlayerCreature* is assumed, the hero pointer reaches it through a converted
// temporary in the frame so the thing stays in esi), std::bitset::test 0x00410DE0 (TC type 0x11,
// the inventory), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0, CCharString(const char*, long)
// 0x0099EBF0 ("EXPRESSION_PICKLOCK" 0x0124F520, "EXPRESSION_PICKPOCKET" 0x0125A47C), CTCInventory::
// IsButtonHeldForExpression(const CCharString&) 0x00582A16, ~CCharString 0x0099EAE0.
// Layout: retail NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar (PDB -4): Type +0x1c (EMiniGameType: 3 pick-pocket, 4 pick-lock),
// Updatable +0x2c.
// Shape: a size-optimised frame-pointer TU (`optimize("y", off)` + `("s", on)`: `push 11h ; pop ebx`, `leave`); the TC
// lookup is the out-parameter GetInterface template (out-of-line bitset test, the type held in ebx for the test, the key
// word and the compare); each case tests `IsButtonHeld("...") ? false : true` on an implicit CCharString conversion
// temporary (re-addressed with `lea`) and VC7.1 cross-jumps the identical tails (the 8-bit `neg/sbb/inc`, the string
// dtor, the flag clear); case 4 is laid out first.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064a568 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Update@CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@UAE_NXZ
// Flags: /O2 /Oy /W3
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCInventory.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
bool NPlayerGui::CDrawQuestInfo::CQuestInfoElementMiniGameBar::Update()
{
    if (Updatable) {
        const CThingPlayerCreature* hero = CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        const CTCInventory* inventory;
        if (IS_THING_ALIVE(hero) && hero->PeekTC(&inventory)) {
            switch (Type) {
            case MINIGAME_PICKPOCKET:
                if (inventory->IsButtonHeldForExpression("EXPRESSION_PICKPOCKET") ? false : true)
                    Updatable = false;
                break;
            case MINIGAME_PICKLOCK:
                if (inventory->IsButtonHeldForExpression("EXPRESSION_PICKLOCK") ? false : true)
                    Updatable = false;
                break;
            }
        }
    }
    return true;
}
