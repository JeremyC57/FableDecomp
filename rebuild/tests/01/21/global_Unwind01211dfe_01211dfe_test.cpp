// Unwind test for 0x01211DFE: the unwind code of 0x00C16F00 that destroys a temporary string of its error texts (~CString 0x00C0BA40). The test of 0x00C16F00 runs the row's own code with every kind
// of file, fault and option; built with /EHsc it throws at each step and checks that every temporary object is destroyed once.
#define main TestOfTheParent
#include "../tests/00/c1/global_ReadDeferredBank_00c16f00_test.cpp"
#undef main

int main()
{
    if (TestOfTheParent()) return 1;
    puts("01211dfe_TEST PASS");
    return 0;
}
