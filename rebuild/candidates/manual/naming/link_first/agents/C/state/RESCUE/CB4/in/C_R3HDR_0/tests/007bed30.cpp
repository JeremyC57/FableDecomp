// Behaviour test for 0x007BED30 NThingShot::CTCShotDefinitionBase::SetKnockDown(bool): stores the flag KnockDown at +0x66 and nothing else.
// Links the row's object. The old test only printed its text.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
int main()
{
    static long memory[64];
    unsigned char* bytes = (unsigned char*)memory;
    std::memset(memory, 0x5a, sizeof(memory));
    NThingShot::CTCShotDefinitionBase* definition = (NThingShot::CTCShotDefinitionBase*)memory;
    definition->SetKnockDown(true);
    if (bytes[0x66] != 1) { std::printf("FAIL1\n"); return 1; }
    definition->SetKnockDown(false);
    if (bytes[0x66] != 0) { std::printf("FAIL2\n"); return 1; }
    for (unsigned int i = 0; i < sizeof(memory); ++i)
        if (i != 0x66 && bytes[i] != 0x5a) { std::printf("FAIL3\n"); return 1; }
    std::printf("OK_007bed30\n");
    return 0;
}
