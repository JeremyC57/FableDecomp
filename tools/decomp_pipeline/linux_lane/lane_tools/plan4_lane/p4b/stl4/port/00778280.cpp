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

   // namespace std

template CShopItem& std::map<long, CShopItem>::operator[](const long&);