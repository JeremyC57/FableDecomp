// CTCShop::UpdateStock() -- advances the shop's stock by the days since it was last checked: per day each stocked item's MaxStock reverts towards the shop def's default by MaxStockRevertPerDay and the item restocks to MaxStock on its restock period (selling SalesPerDay otherwise), or, after a long gap, the revert is applied in bulk either side of the last restock day; stock entries the def no longer lists that are empty and never restock are erased, the special item expires after NumDaysToKeepSpecialItem, and with enough gold donated a random def item at SpecialItemPriceMult may be placed as the new special item; DayLastChecked is brought up to date
// Grade: RELOCATION_MATCH (1988 bytes) -- B12B run 7, v/r19.cpp
// Leaf: ?UpdateStock@CTCShop@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00775350, 1988 bytes, thiscall, plain `ret`; frame 0x54, ebx/ebp/esi/edi.
// Identity (two sources): Ego_r.pdb / FableWin.pdb ?UpdateStock@CTCShop@@QAEXXZ (engine/CTCShop.h FABLE_RETAIL_CTCSHOP declares it);
//   the landed FrameUpdate 0x00775B40 calls it, and OnInitialActivate 0x00775B20 tail-jumps to it.
// Callees: CTCBase::GetDefinitionManager 0x006869D0, CGameDefinitionManager::GetDef<CThingBaseDef> 0x0042AF3C, CDefClassBase::
//   GetSubDef<CShopDef> 0x005130A0, CTCBase::GetWorld 0x00686A70, CTCBase::GetPWorldSeed 0x00686DA0, GFFloatRandom 0x004978A0,
//   GFROR13 0x00497890, rand 0x00BFEB16, _CIpow 0x00BFEB40, _CIfmod 0x00BFEB28, CTCShop::FindDefaultStockItem 0x00772250,
//   Drift 0x007720D0 (?Drift@@YIMMMM@Z, FableWin.pdb / Ego_r name set; expanded at two sites, called at three),
//   vector<long>::_M_insert_overflow 0x00440990, sort<long*> 0x00778540, map<long,CShopItem>::operator[] 0x00778280,
//   _Rb_tree<long,...,CShopItem>::erase(iterator, iterator) 0x007775B0, free 0x00BFEA14.
// Shape notes (what made it match, B12B run 7): the stdlib bodies retail's TU saw are visible but kept out of line (GetDef, GetSubDef,
//   vector<long>::_M_insert_overflow: VC7.1's mod/ref summary then keeps `listed`'s _M_finish in ebx and hoists binary_search's length
//   out of the map loop); distance() dispatches on the iterator category (random-access `last - first` for long*); FableWin's loop-top
//   `start_day` local and its declaration order (unlisted before listed) and max(0.0f, Quantity - SalesPerDay) argument order.
// Pick-any: this object also emits three unreferenced COMDAT copies that differ from the retail copy the linker kept (none is called by
//   this leaf): ??0CShopItem@@QAE@XZ (33 B; retail 0x004D4033 is the 39-byte x87 body of another TU; emitted here because
//   FABLE_RETAIL_CSHOPITEM_INLINE_CTOR puts the constructor in the class, as map::operator[] 0x00778280 expands it),
//   ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z (54 B; retail 0x004292C0) and
//   ?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z (50 B; retail 0x00485FF3). ??0CShopItem is new with this row (the
//   inline-ctor opt-in); it is bound at HEAD to 0x004D4033 and not leaf-referenced (2026-11-21: debt, queued -- coordinator to confirm).
//   Unbound: ??$binary_search@PAJJ@std@@YI_NPAJ0ABJ@Z (48 B) differs from retail's dead out-of-line instance 0x00777700 (52 B, no
//   callers, no binding; it passes a zeroed less<long> temporary). Every other exported COMDAT without a binding line was listed; the
//   STL ones checked by hand are EQ (__lower_bound 0x007771E0). Every leaf-referenced copy is EQ
//   (pickany_vs_retail.py: GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CShopDef> 0x005130A0, _M_insert_overflow 0x00440990,
//   erase 0x007775B0, operator[] 0x00778280, equal_range 0x007776A0, __distance 0x00776CF0, random_shuffle 0x00777080, ...).
// Layout: CTCShop (engine/CTCShop.h) ParentThing +0x04, Stock +0x34, SpecialItem +0x40, DaysSinceSpecialItemPlaced +0x44,
//   DayLastChecked +0x48, GoldDonated +0x4c; CThing DefGlobalIndex +0x8c; CWorld PGameTimeManager +0x1c, CGameTimeManager DayCount
//   +0x14; CShopDef (Ego_r.pdb) DefaultStock +0x40, MaxStockRevertPerDay +0x88, NumDaysToKeepSpecialItem +0xc0,
//   MinAmountBeforeSpecialItem +0xc4, ProbabilityOfSpecialItemPerDay +0xc8, SpecialItemPriceMult +0xcc; CShopItemDef Type +0x28,
//   Item.PriceMultiplier +0x30.
// Debt (same-source helper): Drift (?Drift@@YIMMMM@Z, retail 0x007720D0) has its body here as a `static` copy of the landed row
//   landed row 0x007720D0 (landed under the made-up name MoveTowards, NAME_FIXES_QUEUE acctB_b12b7). Retail expands it at 2 of its 5 call
//   sites, so the body must be visible; internal linkage avoids LNK2005. Fold the two into one Option S unit once the respell lands.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_CSHOPITEM_INLINE_CTOR
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_DISTANCE_CATEGORY_DISPATCH
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_TREE_ITERATOR_TRAITS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY
#define FABLE_RETAIL_STLP_SORT2_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_PASS22_LOWER_BOUND_COMPARE
#define FABLE_RETAIL_STLP_PASS22_LOWER_BOUND_BODY
#define FABLE_RETAIL_STLP_BINARY_SEARCH
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_GFFLOATRANDOM_INLINE
#include <math.h>
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CWorld.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopItemDef.h"
#include "engine/CTCShop.h"
#include "stlport/fable_algorithm.h"
#include "engine/CGameTimeManager.h"
#include "engine/CShopDef.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFPower.h"
// Drift (FableWin.pdb 0x0261C950 / Ego_r name set ?Drift@@YIMMMM@Z, retail 0x007720D0, __fastcall with three stack floats): move
// `value` towards `target` by `step`, snapping when within one step. Its body is in this TU: VC7.1 expands it at two of the five sites.
static float FABLE_FASTCALL Drift(float current, float target, float step)
{
    float diff = current - target;
    if (fabs(diff) < step)
        return target;
    if (diff > 0.0f)
        return current - step;
    return current + step;
}

void CTCShop::UpdateStock()
{
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &thingDef);
    CDefPointer<const CShopDef> shopDef;
    if (!thingDef->GetSubDef(&shopDef))
        return;
    long day = GetWorld().PeekGameTimeManager().GetDayCount();
    long daysSince = day - DayLastChecked;
    if (false) {} else for (std::map<long, CShopItem>::iterator it = Stock.begin(); it != Stock.end(); ++it) {
        CShopItem& item = it->second;
        long start_day = DayLastChecked;
        if (daysSince > 100000) {
            long period = item.RestockPeriod;
            if (period == 0) {
                item.MaxStock = Drift(item.MaxStock, FindDefaultStockItem(it->first)->MaxStock, (float)daysSince * shopDef->MaxStockRevertPerDay);
            } else {
                long lastRestock = ((day - 100000) / period) * period;
                if (lastRestock <= start_day) {
                    item.MaxStock = Drift(item.MaxStock, FindDefaultStockItem(it->first)->MaxStock, (float)daysSince * shopDef->MaxStockRevertPerDay);
                } else {
                    float days = (float)daysSince;
                    item.MaxStock = Drift(item.MaxStock, FindDefaultStockItem(it->first)->MaxStock, (float)(lastRestock - start_day) * shopDef->MaxStockRevertPerDay * days);
                    item.MaxStock = Drift(item.MaxStock, FindDefaultStockItem(it->first)->MaxStock, (float)(day - lastRestock - 100000) * shopDef->MaxStockRevertPerDay * days);
                }
            }
        } else {
            if (false) {} else for (long d = start_day + 1; d <= day; d++) {
                float revert = shopDef->MaxStockRevertPerDay;
                item.MaxStock = Drift(item.MaxStock, FindDefaultStockItem(it->first)->MaxStock, revert);
                if (item.RestockPeriod != 0) {
                    if (d % item.RestockPeriod == 0) {
                        item.Quantity = (std::max)(item.Quantity, item.MaxStock);
                    } else {
                        GFFloatRandom(1.0f, GetPWorldSeed());
                        item.Quantity = (std::max)(0.0f, item.Quantity - item.SalesPerDay);
                    }
                }
            }
        }
    }
    std::vector<long> unlisted;
    std::vector<long> listed;
    if (false) {} else for (const CShopItemDef* def = shopDef->DefaultStock.begin(); def != shopDef->DefaultStock.end(); ++def)
        listed.push_back(def->Type);
    std::sort(listed.begin(), listed.end());
    if (false) {} else for (std::map<long, CShopItem>::iterator it = Stock.begin(); it != Stock.end(); ++it) {
        if (!std::binary_search(listed.begin(), listed.end(), it->first)) {
            if (it->second.Quantity == 0.0f && (it->second.RestockPeriod == 0 || it->second.MaxStock == 0.0f))
                unlisted.push_back(it->first);
        }
    }
    if (false) {} else for (long* key = unlisted.begin(); key != unlisted.end(); ++key)
        Stock.erase(*key);
    if (SpecialItem != -1) {
        DaysSinceSpecialItemPlaced += daysSince;
        if (DaysSinceSpecialItemPlaced > shopDef->NumDaysToKeepSpecialItem) {
            Stock.erase(SpecialItem);
            SpecialItem = -1;
        }
    }
    if (SpecialItem == -1) {
        if (GoldDonated > shopDef->MinAmountBeforeSpecialItem) {
            float chance = GFPower(1.0f - shopDef->ProbabilityOfSpecialItemPerDay, (float)daysSince);
            if (GFFloatRandom(1.0f, GetPWorldSeed()) > chance) {
                GoldDonated -= shopDef->MinAmountBeforeSpecialItem;
                std::vector<long> candidates;
                if (false) {} else for (const CShopItemDef* def = shopDef->DefaultStock.begin(); def != shopDef->DefaultStock.end(); ++def) {
                    if (fabs(def->Item_PriceMultiplier - shopDef->SpecialItemPriceMult) < 0.0001f)
                        candidates.push_back(def->Type);
                }
                if (candidates.size() != 0) {
                    std::random_shuffle(candidates.begin(), candidates.end());
                    SpecialItem = candidates[0];
                    const CShopItem* def = FindDefaultStockItem(SpecialItem);
                    if (def) {
                        Stock[SpecialItem] = *def;
                        Stock[SpecialItem].Quantity = 1.0f;
                    }
                    DaysSinceSpecialItemPlaced = 0;
                }
            }
        }
    }
    DayLastChecked = day;
}