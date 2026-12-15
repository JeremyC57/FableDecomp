// behaviour test for 0x0041CA31 CTCInventory::SetThingToAssign
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_SWAPSETTERS
#include "engine/CTCInventory.h"


static unsigned char storage[sizeof(CTCInventory)];
int main()
{
    memset(storage, 0, sizeof(storage));
    CTCInventory* self = reinterpret_cast<CTCInventory*>(storage);
    self->SetThingToAssign(7L);
    int ok = *reinterpret_cast<long*>(storage + 0x134) == (long)(7L);
    printf(ok ? "CObservable_0041ca31_TEST PASS\n" : "FAIL 0041ca31\n");
    return ok ? 0 : 1;
}
