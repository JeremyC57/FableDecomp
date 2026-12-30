// CTCFineDialogue::Reset() -- the player gets the chance to pay the fine again
// Leaf: ?Reset@CTCFineDialogue@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2780.
#define FABLE_RETAIL_CTCFINEDIALOGUE_RESET
#include "engine/CTCFineDialogue.h"

void CTCFineDialogue::Reset()
{
    GivePlayerChanceToPayFine = true;
}
