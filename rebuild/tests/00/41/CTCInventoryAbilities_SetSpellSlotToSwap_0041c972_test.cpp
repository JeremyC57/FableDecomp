// behaviour test for 0x0041C972 CTCInventoryAbilities::SetSpellSlotToSwap
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SWAPSETTERS
#include "engine/CTCInventoryAbilities.h"


static unsigned char storage[sizeof(CTCInventoryAbilities)];
int main()
{
    memset(storage, 0, sizeof(storage));
    CTCInventoryAbilities* self = reinterpret_cast<CTCInventoryAbilities*>(storage);
    self->SetSpellSlotToSwap(7L);
    int ok = *reinterpret_cast<long*>(storage + 0x138) == (long)(7L);
    printf(ok ? "CObservable_0041c972_TEST PASS\n" : "FAIL 0041c972\n");
    return ok ? 0 : 1;
}
