
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#endif
#include "engine/CCountedPointer.h"
static unsigned destroyed;
class CLipSyncDataBank { public: virtual ~CLipSyncDataBank() { ++destroyed; } };
class ObservedBank : public CLipSyncDataBank { public: ~ObservedBank() { destroyed+=2; } };

int main() {

    CCountedPointer<CLipSyncDataBank>::DeleteData(0);
    assert(destroyed==0);
    CCountedPointer<CLipSyncDataBank>::DeleteData(new ObservedBank);
    assert(destroyed==3);
    puts("00991e10_TEST PASS");
    return 0;
}
