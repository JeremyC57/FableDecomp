// CGameScriptInterface::ConfiscateAllHeroItems -- confiscate present hero inventories
// Retail008986d0,262 bytes.
// Leaf: ?ConfiscateAllHeroItems@CGameScriptInterface@@UBEXXZ
// Header port (HP6, 2026-11-29; RHP5-7 package 3 self_madeup, gen_madeup.py): defined on the real class of
//   engine/CGameScriptInterface.h (declaration line 190, virtual, opt-in FABLE_RETAIL_NSCRIPT), the Ego_r.pdb / FableWin.pdb spelling.
//   Was ?ConfiscateAllHeroItems@CGameScriptInterfaceMethods@@QBEXXZ (the local stand-in `struct CGameScriptInterfaceMethods:CGameScriptInterface{void...`).
//   Body unchanged.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCHEROSTATS_CONFISCATE   // CTCHeroStats::SetMoneyAsConfiscated 0x0057C999
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CTCHeroStats.h"

void CGameScriptInterface::ConfiscateAllHeroItems() const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        NInventory::CTCInventoryBase* inventory;
        if (hero->GetTC(TCI_INVENTORY, &inventory))
            inventory->ConfiscateAllItems();
        if (hero->GetTC(TCI_INVENTORY_WEAPONS, &inventory))
            inventory->ConfiscateAllItems();
        if (hero->GetTC(TCI_INVENTORY_CLOTHING, &inventory))
            inventory->ConfiscateAllItems();
        CTCHeroStats* stats;
        if (hero->GetTC(TCI_HERO_STATS, &stats))
            stats->SetMoneyAsConfiscated(true);
    }
}
