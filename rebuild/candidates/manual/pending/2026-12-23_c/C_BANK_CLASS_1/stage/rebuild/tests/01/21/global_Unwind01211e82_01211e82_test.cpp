// Unwind test for 0x01211E82: the unwind code of 0x00C17640 that destroys the log (~CLoadLog 0x00C30940). The test of 0x00C17640 runs the row's own code with every kind
// of file, fault and option; built with /EHsc it throws at each step and checks that every temporary object is destroyed once.
#define main TestOfTheParent
#include "../tests/00/c1/global_OpenBankFile_00c17640_test.cpp"
#undef main

int main()
{
    if (TestOfTheParent()) return 1;
    puts("01211e82_TEST PASS");
    return 0;
}
