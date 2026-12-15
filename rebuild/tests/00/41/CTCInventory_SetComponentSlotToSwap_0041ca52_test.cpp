// behaviour test for 0x0041CA52 CTCInventory::SetComponentSlotToSwap
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_SWAPSETTERS
#include "engine/CTCInventory.h"


static long probe;
static unsigned char storage[sizeof(CTCInventory)];
int main()
{
    memset(storage, 0, sizeof(storage));
    CTCInventory* self = reinterpret_cast<CTCInventory*>(storage);
    self->SetComponentSlotToSwap((NUISystem::CComponent*)&probe);
    int ok = *reinterpret_cast<NUISystem::CComponent**>(storage + 0x13c) == (NUISystem::CComponent*)((NUISystem::CComponent*)&probe);
    printf(ok ? "PASS_0041ca52\n" : "FAIL 0041ca52\n");
    return ok ? 0 : 1;
}
