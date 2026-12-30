// CTCBuyableHouse::HasMultipleDressLevels  @ 0x006bf7f0
// Leaf: ?HasMultipleDressLevels@CTCBuyableHouse@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF7F0.
#define FABLE_RETAIL_CTCBUYABLEHOUSE_HASMULTIPLEDRESSLEVELS_ONE
#include "engine/CTCBuyableHouse.h"

class CDefPointeeBase { public:           // the house definition, seen through the pointer that CTCBuyableHouse holds
    char pad0[0x28];
    int* first;                           // +0x28 the dress levels
    int* last;                            // +0x2c
};

bool CTCBuyableHouse::HasMultipleDressLevels() const
{
    const CDefPointeeBase* def = PDef_Object;
    if (def != 0) {
        unsigned int count = (unsigned int)(def->last - def->first);
        if (count > 1)
            return true;
    }
    return false;
}
