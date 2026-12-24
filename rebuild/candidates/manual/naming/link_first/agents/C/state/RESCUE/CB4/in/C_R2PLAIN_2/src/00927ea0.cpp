// CAIStateGroup_SetupWares::InitCreaturePosition() -- shopkeeper arrives: stock or clear the shop display
// Leaf: ?InitCreaturePosition@CAIStateGroup_SetupWares@@UAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00927EA0, length 131 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface on the brain's creature, type 0x90 = bit
// 16 of the presence word at +0x30), CTCShopKeeper::GetShopTC @ 0x00798F50, CTCShop::IsOpeningHours
// @ 0x00773950, CTCShop::RemoveStockItemsFromShop @ 0x00773E10, CTCShop::StockDisplay @ 0x00774C60,
// CTCShop::SetStockState(long) @ 0x00773C00, CTCShop::IsPermanentlyStocked @ 0x007721A0 (manifest labels).
//
// Shape: the shopkeeper component comes from the bool GetInterface (a miss jumps straight to the final
// `xor al,al` tail); its shop (kept in esi) is null-tested. During opening hours the stock is cleared,
// re-displayed and the stock state reset (0); outside them a shop that is not permanently stocked is emptied.
// Every path returns false (this override never places the creature); retail tail-duplicates the
// `pop esi ; xor al,al` epilogue into the opening-hours arm.
// NF565 (2026-12-01, NF554 slot-named row, slot 3 of vftable 0x0128AD04): onto engine/CAIStateGroup_SetupWares.h ((no opt-in: the header is the PDB class)), the PDB member ?InitCreaturePosition@CAIStateGroup_SetupWares@@UAE_NXZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 3); NF563-2: retail slots 2 / 4 agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?InitCreaturePosition@CAIStateGroup_SetupWares@@QAE_NXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_JackDragon.h"
#include "engine/CAIStateGroup_SetupWares.h"

class CTCShop { public:
    bool IsOpeningHours() const;                    // 0x00773950
    void RemoveStockItemsFromShop();            // 0x00773E10
    void StockDisplay();                        // 0x00774C60
    enum ESTOCK_STATE { STOCKED_YES = 0, STOCKED_NO = 1, STOCKED_DONTKNOW = 2 };   // both PDBs, engine/CTCShop.h
    void SetStockState(ESTOCK_STATE state);             // 0x00773C00
    bool IsPermanentlyStocked() const;                // 0x007721A0
};
class CTCShopKeeper { public:                          // interface type 0x90 component
public:
    CTCShop* GetShopTC() const;   // 0x00798F50
};

bool CAIStateGroup_SetupWares::InitCreaturePosition()
{
    CTCShopKeeper* shopKeeper;
    if (GetCreature().GetTC(TCI_SHOP_KEEPER, &shopKeeper)) {
        CTCShop* shop = shopKeeper->GetShopTC();
        if (shop != 0) {
            if (shop->IsOpeningHours()) {
                shop->RemoveStockItemsFromShop();
                shop->StockDisplay();
                shop->SetStockState(CTCShop::STOCKED_YES);
            } else if (!shop->IsPermanentlyStocked()) {
                shop->RemoveStockItemsFromShop();
            }
        }
    }
    return false;
}
