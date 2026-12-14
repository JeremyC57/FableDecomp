#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_CTCDHEROSUIT_PASS33
#include "engine/CTCDHeroSuit.h"

int main()
{
    ETCInterfaceType (FABLE_FASTCALL *query)() = &CTCDHeroSuit::StatGetInterfaceType;
    if (static_cast<int>(query()) != 93) return 1;
    if (query() != TCI_HERO_SUIT) return 2;
    puts("007ff460_TEST PASS");
    return 0;
}
