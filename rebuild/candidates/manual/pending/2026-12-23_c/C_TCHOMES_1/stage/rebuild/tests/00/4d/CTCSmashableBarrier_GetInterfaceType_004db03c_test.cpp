// Test for 0x004DB03C CTCSmashableBase::GetInterfaceType: it returns the class's interface type 0x4E.
// The row's own source is compiled in. The body reads no member, so no constructor (and no class table) is needed.
#include <stdio.h>
#include "../src/compiled/00/4d/CTCSmashableBarrier_GetInterfaceType_004db03c.cpp"
int main()
{
    void* storage[16] = { 0 };
    const CTCSmashableBase* p = (const CTCSmashableBase*)storage;
    if ((long)p->CTCSmashableBase::GetInterfaceType() != 0x4E) { printf("004db03c_TEST FAIL\n"); return 1; }
    printf("004db03c_TEST PASS\n");
    return 0;
}
