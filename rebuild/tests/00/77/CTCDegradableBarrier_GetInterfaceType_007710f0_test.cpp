// Test for 0x007710F0 CTCDegradableBase::GetInterfaceType: it returns the class's interface type 0x67.
// The row's own source is compiled in. The body reads no member, so no constructor (and no class table) is needed.
#include <stdio.h>
#include "../src/compiled/00/77/CTCDegradableBarrier_GetInterfaceType_007710f0.cpp"
int main()
{
    void* storage[16] = { 0 };
    const CTCDegradableBase* p = (const CTCDegradableBase*)storage;
    if ((long)p->CTCDegradableBase::GetInterfaceType() != 0x67) { printf("007710f0_TEST FAIL\n"); return 1; }
    printf("007710f0_TEST PASS\n");
    return 0;
}
