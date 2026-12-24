// Behaviour test for 0x00863260 CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool): stores the flag at +0x08 and nothing else.
// Links the row's object. The old test defined the function itself; both of its checks (true, then false) stand here, with the bytes beside the flag.
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGBODYREORIENTER_STILLCHECKING
#define FABLE_RETAIL_CHECK_BODY_REORIENTATION_PASS30
#include "engine/CThingBodyReorienter.h"
int main()
{
    static long memory[16];
    unsigned char* bytes = (unsigned char*)memory;
    std::memset(memory, 0x5a, sizeof(memory));
    CThingBodyReorienter* reorienter = (CThingBodyReorienter*)memory;
    bytes[8] = 0;
    reorienter->SetStillCheckingForReorientationAngle(true);
    if (bytes[8] != 1) { std::printf("FAIL1\n"); return 1; }
    reorienter->SetStillCheckingForReorientationAngle(false);
    if (bytes[8] != 0) { std::printf("FAIL2\n"); return 1; }
    for (unsigned int i = 0; i < sizeof(memory); ++i)
        if (i != 8 && bytes[i] != 0x5a) { std::printf("FAIL3\n"); return 1; }
    std::printf("STILL_CHECKING_OK\n");
    return 0;
}
