// Behaviour test for 0x004CD1A0 CThing::SerialiseGameState: a non-virtual (qualified) call returns true and reads nothing.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include <stdio.h>
#include "fable_string.h"
#include "engine/CThing.h"
int main(void)
{
    static long thingStorage[0x98 / 4];
    static long contextStorage[16];
    CThing* thing = (CThing*)thingStorage;
    CPersistContext& context = *(CPersistContext*)contextStorage;
    bool ok = thing->CThing::SerialiseGameState(context) == true;
    printf(ok ? "PASS_004cd1a0\n" : "FAIL_004cd1a0\n");
    return ok ? 0 : 1;
}
