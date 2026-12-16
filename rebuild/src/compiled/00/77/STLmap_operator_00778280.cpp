// std::map::operator[](const long& k) -- STLport subscript of CTCShop's map<long, CShopItem>: lower_bound the key, insert {key, CShopItem()} at that hint when absent, return the stock record
// Leaf: ??A?$map@JVCShopItem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@3@@std@@QAEAAVCShopItem@@ABJ@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00778280, 189 bytes, __fastcall `ret 4`.
// Identity: callers CTCShop::CTCShop 0x007744A0, CTCShop_OnInitialActivate 0x00775350, CPersistentShop_TransferStockItems
//   0x00775C60 (14 sites); the landed _Rb_tree<long, pair<const long, CShopItem> >::_M_insert 0x00777790 names the tree.
//   CShopItem is the 28-byte Ego_r.pdb record (as landed CTCShop::CTCShop 0x007744A0 models it).
// Callees: insert_unique(iterator, const value_type&) @ 0x00777BA0 (the hint insert; iterator built in its slot, result
//   through the dead `k` slot).
// Shape: STLport 4.6 map::operator[] with _M_lower_bound inlined (the landed twin 0x009913D0 template); CShopItem's
//   default ctor stores {0, 1.0f, 0, 1, 0, 0, 0} into the frame temporary, and its implicit copy is the 7-dword `rep movsd`
//   into the value_type temporary.
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"

class CShopItem {                               // 28 bytes (Ego_r.pdb; a class in the PDB name sets)
public:
    float Quantity;                             // +0x00
    float PriceMultiplier;                      // +0x04
    float MaxStock;                             // +0x08
    long  RestockPeriod;                        // +0x0c
    float RestockPeriodRandomness;              // +0x10
    float SalesPerDay;                          // +0x14
    float SalesPerDayRandomness;                // +0x18
    CShopItem()
        : Quantity(0.0f), PriceMultiplier(1.0f), MaxStock(0.0f), RestockPeriod(1), RestockPeriodRandomness(0.0f),
          SalesPerDay(0.0f), SalesPerDayRandomness(0.0f) { }
};


template CShopItem& std::map<long, CShopItem>::operator[](const long&);