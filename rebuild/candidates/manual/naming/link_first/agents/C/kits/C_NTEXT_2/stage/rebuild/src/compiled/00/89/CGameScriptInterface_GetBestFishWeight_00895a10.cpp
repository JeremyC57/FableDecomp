// CGameScriptInterface::GetBestFishWeight(const CCharString& name) const -- the weight of the best fish of a kind that the living hero has caught, else 0
// Leaf: ?GetBestFishWeight@CGameScriptInterface@@UBEMABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00895A10; class table slot 246.
// Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::GetPControlledCreature 0x00487DC0, the LowerBound of the interface map 0x0040F020 (GetTC is
//   expanded), CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410, NInventory::CTCInventoryBase::GetBestFishWeight 0x005BFC90.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CDefPointer.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
namespace NUISystem { class CComponent; }
#include "engine/NInventory_CTCInventoryBase.h"

float CGameScriptInterface::GetBestFishWeight(const CCharString& name) const
{
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (hero && !hero->IsDead()) {
        NInventory::CTCInventoryBase* inventory;
        if (hero->GetTC(TCI_INVENTORY, &inventory) && inventory) {
            long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
            if (def_index)
                return inventory->GetBestFishWeight(def_index);
        }
    }
    return 0.0f;
}
