// Leaf: ?StatGetInterfaceType@CTCDHeroSuit@@SI?AW4ETCInterfaceType@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCDHEROSUIT_PASS33
#include "engine/CTCDHeroSuit.h"

ETCInterfaceType FABLE_FASTCALL CTCDHeroSuit::StatGetInterfaceType()
{
    return TCI_HERO_SUIT;
}
