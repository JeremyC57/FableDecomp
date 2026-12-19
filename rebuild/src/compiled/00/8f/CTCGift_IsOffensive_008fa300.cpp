// CTCGift::IsOffensive -- LF1 link-first respell (group 1)
// Leaf: ?IsOffensive@CTCGift@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FA300
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb CTCGift predicate (IsRomantic / IsFriendly / IsOffensive), each a one-line call of the private HasGiftType (0x008FA280) with gift type 1 / 0 / 2; FableWin places the three right after HasGiftType in this order.
//   Was the stand-in `CallWith_008fa300` (made-up CClass_008fa300 view).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#define FABLE_RETAIL_CTCGIFT_HASGIFTTYPE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCGift.h"
bool CTCGift::IsOffensive() const
{
    return HasGiftType(static_cast<EGiftType>(2));
}
