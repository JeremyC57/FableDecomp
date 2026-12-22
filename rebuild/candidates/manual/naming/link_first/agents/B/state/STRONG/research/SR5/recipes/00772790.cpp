// Leaf: ?GetDaysTillRestock@CTCShop@@QBEJJ@Z
// CTCShop::GetDaysTillRestock(long) -- days until the given stock entry restocks: looks the key up in the restock map (+0x34) and returns `interval - day % interval` (0 when the key is unknown or its interval is 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00772790, length 80 bytes.
// Callees: the restock map's find @ 0x00777170 (VC6-era tree: head pointer at +0 of the map, key at node +0x10 compared
// signed, iterator returned through the hidden pointer, `ret 8`), CTCBase::GetWorld @ 0x00686A70 (the manifest label
// "CViewBase::GetDisplayEngine" is propagated); the world's game-time manager (+0x1c, engine/CWorld.h
// PGameTimeManager_ptr) holds the day counter at +0x14.
// Shape: the iterator lives in the `push ecx` slot (a 4-byte class with a user constructor, returned by hidden pointer);
// the key's own argument slot is passed by address (`const long&`); end() is the map's head word (`cmp ebx,[edi]`);
// the interval is re-read for the divide; `idiv` remainder subtracted from the interval.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKQUERIES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#include "engine/CTCShop.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"

long CTCShop::GetDaysTillRestock(long item) const
{
    std::map<long, CShopItem>::const_iterator it = Stock.find(item);
    if (it != Stock.end() && it->second.RestockPeriod != 0) {
        long day = GetWorld().GetGameTimeManager().GetDayCount();
        return it->second.RestockPeriod - day % it->second.RestockPeriod;
    }
    return 0;
}
