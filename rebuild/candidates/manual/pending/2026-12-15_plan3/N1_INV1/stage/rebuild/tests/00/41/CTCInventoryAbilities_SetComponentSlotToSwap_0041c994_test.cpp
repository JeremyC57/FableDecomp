// behaviour test for 0x0041C994 CTCInventoryAbilities::SetComponentSlotToSwap
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_SWAPSETTERS
#include "engine/CTCInventoryAbilities.h"


static long probe;
static unsigned char storage[sizeof(CTCInventoryAbilities)];
int main()
{
    memset(storage, 0, sizeof(storage));
    CTCInventoryAbilities* self = reinterpret_cast<CTCInventoryAbilities*>(storage);
    self->SetComponentSlotToSwap((NUISystem::CComponent*)&probe);
    int ok = *reinterpret_cast<NUISystem::CComponent**>(storage + 0x13c) == (NUISystem::CComponent*)((NUISystem::CComponent*)&probe);
    printf(ok ? "CObservable_0041c994_TEST PASS\n" : "FAIL 0041c994\n");
    return ok ? 0 : 1;
}
