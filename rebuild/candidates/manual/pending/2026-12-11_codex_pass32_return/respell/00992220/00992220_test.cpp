
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#endif
#include "engine/CCountedPointer.h"
class CLipSyncDataBank {};
static unsigned dropped;
template<> void __fastcall CCountedPointer<CLipSyncDataBank>::DeleteData(void* p) {
    ++dropped; delete static_cast<CLipSyncDataBank*>(p);
}

int main() {

    CCountedPointer<CLipSyncDataBank> first;
    first.Reset(0);
    assert(!first.Data && !first.Info && !dropped);
    CLipSyncDataBank* a=new CLipSyncDataBank;
    first.Reset(a);
    assert(first.Data==a && first.Info->Data==a && first.Info->RefCount==1);
    assert(first.Info->DeleteFunc==&CCountedPointer<CLipSyncDataBank>::DeleteData);
    {
        CCountedPointer<CLipSyncDataBank> second(first);
        first.Reset(new CLipSyncDataBank);
        assert(second.Data==a && second.Info->RefCount==1 && !dropped);
        first.Reset(0);
        assert(!first.Data && !first.Info && dropped==1);
    }
    assert(dropped==2);
    puts("00992220_TEST PASS");
    return 0;
}
