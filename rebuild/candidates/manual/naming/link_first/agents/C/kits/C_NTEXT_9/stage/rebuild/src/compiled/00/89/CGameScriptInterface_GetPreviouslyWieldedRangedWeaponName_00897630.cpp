// CGameScriptInterface::GetPreviouslyWieldedRangedWeaponName(CCharString&) -- resolve the previous weapon definition name
// Retail 00897630; actual ROOT fable_string and native inventory offsets; ranged always true.
// Leaf: ?GetPreviouslyWieldedRangedWeaponName@CGameScriptInterface@@UBE_NAAVCCharString@@@Z
// Header port (HP6, 2026-11-29; RHP5-7 package 3 self_madeup, gen_madeup.py): defined on the real class of
//   engine/CGameScriptInterface.h (declaration line 253, virtual, opt-in FABLE_RETAIL_NSCRIPT), the Ego_r.pdb / FableWin.pdb spelling.
//   Was ?GetPreviouslyWieldedRangedWeaponName@CGameScriptInterfaceMethods@@QBE_NAAVCCharString@@@Z (the local stand-in `struct CGameScriptInterfaceMethods:CGameScriptInterface {boo...`).
//   Body unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"

bool CGameScriptInterface::GetPreviouslyWieldedRangedWeaponName(CCharString& result) const
{
    const CTCInventoryWeapons* inventory;
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead() && hero->PeekTC(TCI_INVENTORY_WEAPONS, &inventory)) {
        long index = inventory->PreviouslyWieldedRangedWeaponDefIndex;
        if (index > 0) {
            {
                CCharString name = DefinitionManager->GetDefNameFromGlobalIndex(index).GetString();
                result = name;
            }
            if (result != "")
                return true;
        }
    }
    return true;
}
