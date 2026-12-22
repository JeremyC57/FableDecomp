// Test for 0x004DE643 CTCActivationReceptorBase::GetInterfaceType: the method returns the interface type of the activation receptors, 0x65.
// The row's own source is compiled in. The body reads no member, so no constructor (and no vftable) is needed.
#include <stdio.h>
#include "../src/compiled/00/4d/CTCActivationReceptorCreatureGenerator_GetInterfaceType_004de643.cpp"
int main()
{
    void* storage[32] = { 0 };
    const CTCActivationReceptorBase* p = (const CTCActivationReceptorBase*)storage;
    if ((long)p->CTCActivationReceptorBase::GetInterfaceType() != 0x65) { printf("004de643_TEST FAIL\n"); return 1; }
    printf("004de643_TEST PASS\n");
    return 0;
}
